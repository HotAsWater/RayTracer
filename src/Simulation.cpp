#include "Simulation.hpp"
#include <typeinfo>

namespace RayTracer
{
	Simulation::Simulation(const std::string &scene_file, bool sfml)
	: _currentSceneFile(scene_file), _liveDisplay(sfml) {}

	void Simulation::startSimulation()
	{
		_mainScene.createSceneFromFile(_currentSceneFile);
		RayTracer::Camera cam = _mainScene.getCamera();
		double width = cam.getWidth();
		double height = cam.getHeight();

		auto pixels = initializePixelBuffer(width, height);

		_bvhRoot = _mainScene.getBVHTree();
		_primitives = _mainScene.getPrimitives();
		_lights = _mainScene.getLights();

		launchRenderThreads(pixels, cam, width, height);

		writeColorsToPPM(pixels, width, height);
	}

	std::vector<std::vector<RayTracer::Color>> Simulation::initializePixelBuffer(int width, int height)
	{
		std::vector<std::vector<RayTracer::Color>> pixels(height);
		for (auto& row : pixels)
			row.resize(width);
		return pixels;
	}

	void Simulation::launchRenderThreads(
		std::vector<std::vector<RayTracer::Color>>& pixels,
		const RayTracer::Camera& cam,
		int width, int height)
	{
		if (_liveDisplay) {
			auto windowAtt = std::make_shared<RayTracer::WindowAtt>();
			
			_SFMLWindow = std::make_shared<RayTracer::SFML>(width, height);
			
			windowAtt->setObserver(_SFMLWindow);
			windowAtt->createImage(width, height);

			auto updateImageFn = [windowAtt](int x, int y, const sf::Color& color) {
				windowAtt->updateImage(x, y, color);
			};
			auto notifyFn = [windowAtt]() {
				windowAtt->notifyObserver();
			};

			startWorkerThreads(pixels, cam, width, height,
								updateImageFn, notifyFn);
		} else {
			startWorkerThreads(pixels, cam, width, height,
								[](int, int, const sf::Color&) {}, []() {});
		}
	}

	template <typename UpdateFn, typename NotifyFn>
	void Simulation::startWorkerThreads(
		std::vector<std::vector<RayTracer::Color>>& pixels,
		const RayTracer::Camera& cam,
		int width, int height,
		UpdateFn updateImageFn, NotifyFn notifyFn)
	{
		std::atomic<int> nextRow(0);
		unsigned int numThreads = std::thread::hardware_concurrency();
		if (numThreads == 0) numThreads = 4;

		std::vector<std::thread> threads;

		auto worker = [&]() {
			RayTracer::HitRecord closestHit;
			while (true) {
				int y = nextRow.fetch_add(1);
				if (y >= height) break;

				for (int x = 0; x < width; ++x) {
					closestHit.setT(DBL_MAX);
					RayTracer::Color color = computePixelColor(cam, x, y, width, height, closestHit);
					pixels[height - y - 1][x] = color;
					updateImageFn(x, height - y - 1, toSFColor(color));
				}
				notifyFn();
			}
		};

		for (unsigned int i = 0; i < numThreads; ++i)
			threads.emplace_back(worker);

		if (_SFMLWindow) {
			_SFMLWindow->startDisplay(width, height);
		}

		for (auto& t : threads)
			t.join();
	}


	RayTracer::Color Simulation::computePixelColor(
		const RayTracer::Camera& cam,
		int x, int y, int width, int height, RayTracer::HitRecord &closestHit)
	{
		double u = double(x) / width;
		double v = double(y) / height;

		RayTracer::Ray ray = cam.ray(u, v);

		bool shapeHit = _bvhRoot->intersect(ray, closestHit);

		Math::Vec3 totalLight = {0, 0, 0};
		if (shapeHit) {
			for (const auto& light : _lights)
				totalLight += light->computeLightContribution(closestHit, _primitives);
		}

		return closestHit.getMaterial().getColor() * totalLight;
	}

	void Simulation::writeColorsToPPM(const std::vector<std::vector<RayTracer::Color>> &pixels, double width, double height)
	{
		std::ofstream MyFile("screenshots/test.ppm", std::ofstream::out);

		MyFile << "P3\n" << int(width) << " " << int(height) << "\n255\n\n";
		for (auto colone : pixels) {
			for (auto chr : colone) {
				MyFile << ConvertColorToString(chr);
			}
		}
		MyFile.close();
	}

	std::string Simulation::ConvertColorToString(const RayTracer::Color &color)
	{
		std::string result = "";

		result += std::to_string(static_cast<int> (std::clamp((color.getR() * 255.0), 0.0, 255.0))) + " ";
		result += std::to_string(static_cast<int> (std::clamp((color.getG() * 255.0), 0.0, 255.0))) + " ";
		result += std::to_string(static_cast<int> (std::clamp((color.getB() * 255.0), 0.0, 255.0))) + "\n";
		return result;
	}

	sf::Color Simulation::toSFColor(const RayTracer::Color& color)
	{
		return sf::Color(
			static_cast<sf::Uint8>(std::clamp(color.getR(), 0.0, 1.0) * 255),
			static_cast<sf::Uint8>(std::clamp(color.getG(), 0.0, 1.0) * 255),
			static_cast<sf::Uint8>(std::clamp(color.getB(), 0.0, 1.0) * 255)
		);
	}
}