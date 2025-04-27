#include "Simulation.hpp"

#define WIDTH 1920.0
#define HEIGHT 1080.0

namespace RayTracer
{
	Simulation::Simulation(const std::string &scene_file)
	: _currentSceneFile(scene_file) {}

	void Simulation::startSimulation(void)
	{
		_mainScene.createSceneFromFile(_currentSceneFile);
		std::vector<std::vector<std::string>> pixels;

		std::vector<std::shared_ptr<RayTracer::IPrimitives>> allPrimitives = _mainScene.getPrimitives();
		std::vector<std::shared_ptr<RayTracer::ILights>> allLights = _mainScene.getLights();
		
		RayTracer::Camera cam = _mainScene.getCamera();

		double width = cam.getWidth();
		double height = cam.getHeight();

		for (double y = 0; y < height; ++y)
		{
			std::vector<std::string> ligne;
			for (double x = 0; x < width; ++x)
			{
				double u = x / width;
				double v = y / height;
				RayTracer::Ray ray = cam.ray(u, v);
				RayTracer::HitRecord closestHit;

				bool shapeHit = false;
				for (auto prim : allPrimitives) {
					RayTracer::HitRecord tmpRecord;
					if (prim->hit(ray, tmpRecord) && tmpRecord.getT() < closestHit.getT()) {
						closestHit = tmpRecord;
						shapeHit = true;
					}
				}

				Math::Vec3 totalLight = {0,0,0};
				if (shapeHit) {
					for (auto light : allLights) {
						totalLight += light->computeLightContribution(closestHit);
					}
				}

				ligne.push_back(ConvertColorToString(closestHit.getMaterial().getColor() * totalLight));
			}
			pixels.insert(pixels.begin(), ligne);
		}
		writeColorsToPPM(pixels, width, height);
	}

	void Simulation::writeColorsToPPM(const std::vector<std::vector<std::string>> &pixels, double width, double height)
	{
		std::ofstream MyFile("screenshots/test.ppm", std::ofstream::out);

		MyFile << "P3\n" << int(width) << " " << int(height) << "\n255\n\n";
		for (auto colone : pixels) {
			for (auto chr : colone) {
				MyFile << chr;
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
}