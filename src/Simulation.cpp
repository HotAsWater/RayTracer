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
		std::vector<std::vector<std::string>> screen;

		std::vector<std::shared_ptr<RayTracer::IPrimitives>> allPrimitives = _mainScene.getPrimitives();
		std::vector<std::shared_ptr<RayTracer::ILights>> allLights = _mainScene.getLights();
		
		RayTracer::Camera cam = _mainScene.getCamera();

		for (double y = 0; y < HEIGHT; ++y)
		{
			std::vector<std::string> lignes;
			for (double x = 0; x < WIDTH; ++x)
			{
				double u = x / WIDTH;
				double v = y / HEIGHT;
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

				lignes.push_back(ConvertColorToString(closestHit.getMaterial().getColor() * totalLight));
			}
			screen.insert(screen.begin(), lignes);
		}

		std::ofstream MyFile("test.ppm", std::ofstream::out);

		MyFile << "P3\n1920 1080\n255\n\n";
		for (auto colone : screen) {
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