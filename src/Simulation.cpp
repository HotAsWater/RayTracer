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

	    const auto& bvhRoot = _mainScene.getBVHTree();
	    const auto& primitives = _mainScene.getPrimitives();
	    const auto& lights = _mainScene.getLights();

	    launchRenderThreads(pixels, cam, bvhRoot, primitives, lights, width, height);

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
	    const std::shared_ptr<RayTracer::BVHNode>& bvhRoot,
	    const std::vector<std::shared_ptr<RayTracer::IPrimitives>>& primitives,
	    const std::vector<std::shared_ptr<RayTracer::ILights>>& lights,
	    int width, int height)
	{
		auto windowAtt = std::make_shared<RayTracer::WindowAtt>();
		_SFMLWindow = std::make_shared<RayTracer::SFML>(width, height);

		windowAtt->setObserver(_SFMLWindow);
		windowAtt->createImage(width, height);

	    std::atomic<int> nextRow(0);
	    unsigned int numThreads = std::thread::hardware_concurrency();
	    if (numThreads == 0) numThreads = 4;

	    std::vector<std::thread> threads;

	    auto worker = [&]() {
	        while (true) {
	            int y = nextRow.fetch_add(1);
	            if (y >= height) break;
	            RayTracer::HitRecord closestHit;

	            for (int x = 0; x < width; ++x) {
	            	closestHit.setT(DBL_MAX);
	            	RayTracer::Color color = computePixelColor(cam, bvhRoot, primitives, lights, x, y, width, height, closestHit);
	                pixels[height - y - 1][x] = color;
	                windowAtt->updateImage(x, height - y - 1, toSFColor(color));
	            }
	            windowAtt->notifyObserver();
	        }
	    };


	    for (unsigned int i = 0; i < numThreads; ++i)
	        threads.emplace_back(worker);

	    _SFMLWindow->startDisplay(width, height);
	    
	    for (auto& t : threads)
	        t.join();
	}

	RayTracer::Color Simulation::computePixelColor(
	    const RayTracer::Camera& cam,
	    const std::shared_ptr<RayTracer::BVHNode>& bvhRoot,
	    const std::vector<std::shared_ptr<RayTracer::IPrimitives>>& primitives,
	    const std::vector<std::shared_ptr<RayTracer::ILights>>& lights,
	    int x, int y, int width, int height, RayTracer::HitRecord &closestHit)
	{
	    double u = double(x) / width;
	    double v = double(y) / height;

	    RayTracer::Ray ray = cam.ray(u, v);

	    bool shapeHit = bvhRoot->intersect(ray, closestHit);

	    Math::Vec3 totalLight = {0, 0, 0};
	    if (shapeHit) {
	        for (const auto& light : lights)
	            totalLight += light->computeLightContribution(closestHit, primitives);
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