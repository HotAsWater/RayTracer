#pragma once

#include "scene/Scene.hpp"
#include "SFMLWindow.hpp"
#include "WindowAtt.hpp"

#include <iostream>
#include <fstream>
#include <string>
#include <algorithm>
#include <thread>
#include <atomic>
#include <mutex>

namespace RayTracer
{
	class Simulation {
	private:
		std::string _currentSceneFile;
		RayTracer::Scene _mainScene;

		bool _liveDisplay;
		std::shared_ptr<RayTracer::SFML> _SFMLWindow;
	public:
		Simulation(const std::string &scene_file, bool sfml);

		void startSimulation(void);
		std::vector<std::vector<RayTracer::Color>> initializePixelBuffer(int width, int height);

		void launchRenderThreads(
		    std::vector<std::vector<RayTracer::Color>>& pixels,
		    const RayTracer::Camera& cam,
		    const std::shared_ptr<RayTracer::BVHNode>& bvhRoot,
		    const std::vector<std::shared_ptr<RayTracer::IPrimitives>>& primitives,
		    const std::vector<std::shared_ptr<RayTracer::ILights>>& lights,
		    int width, int height);

		RayTracer::Color computePixelColor(
		    const RayTracer::Camera& cam,
		    const std::shared_ptr<RayTracer::BVHNode>& bvhRoot,
		    const std::vector<std::shared_ptr<RayTracer::IPrimitives>>& primitives,
		    const std::vector<std::shared_ptr<RayTracer::ILights>>& lights,
		    int x, int y, int width, int height, RayTracer::HitRecord &closestHit);

		std::string ConvertColorToString(const RayTracer::Color &color);
		sf::Color toSFColor(const RayTracer::Color& color);
		void writeColorsToPPM(const std::vector<std::vector<RayTracer::Color>> &pixels, double width, double height);
	protected:
	};
}