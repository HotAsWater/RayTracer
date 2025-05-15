#pragma once

#include "scene/Scene.hpp"

#include <iostream>
#include <fstream>
#include <string>
#include <algorithm>

namespace RayTracer
{
	class Simulation {
	private:
		std::string _currentSceneFile;
		RayTracer::Scene _mainScene;
	public:
		Simulation(const std::string &scene_file);

		void startSimulation(void);
		std::string ConvertColorToString(const RayTracer::Color &color);
		void writeColorsToPPM(const std::vector<std::vector<std::string>> &pixels, double width, double height);
	protected:
	};
}