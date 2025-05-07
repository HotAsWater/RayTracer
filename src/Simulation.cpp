#include "Simulation.hpp"
#include <typeinfo>

namespace RayTracer
{
	Simulation::Simulation(const std::string &scene_file)
	: _currentSceneFile(scene_file) {}

	void Simulation::startSimulation(void)
	{
		_mainScene.createSceneFromFile(_currentSceneFile);
		
		std::vector<std::vector<std::string>> pixels;
		std::vector<std::string> ligne;
		
		RayTracer::Camera cam = _mainScene.getCamera();

		double width = cam.getWidth();
		double height = cam.getHeight();

		const auto &prims = _mainScene.getPrimitives();
		const auto &lights = _mainScene.getLights();

		RayTracer::HitRecord closestHit;
		RayTracer::HitRecord tmpRecord;
		
		double u;
		double v;

		for (double y = 0; y < height; ++y)
		{
			for (double x = 0; x < width; ++x)
			{
				u = x / width;
				v = y / height;
				
				RayTracer::Ray ray = cam.ray(u, v);
				closestHit.setT(DBL_MAX);
				bool shapeHit = false;
				
				for (const auto &prim : prims) {
					if (prim->hit(ray, tmpRecord) && tmpRecord.getT() < closestHit.getT()) {
						closestHit = tmpRecord;
						shapeHit = true;
					}
				}

				Math::Vec3 totalLight = {0,0,0};
				if (shapeHit) {
					for (const auto &light : lights) {
						totalLight += light->computeLightContribution(closestHit, prims);
					}
				}

				ligne.push_back(ConvertColorToString(closestHit.getMaterial().getColor() * totalLight));
			}
			pixels.insert(pixels.begin(), ligne);
			ligne.clear();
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