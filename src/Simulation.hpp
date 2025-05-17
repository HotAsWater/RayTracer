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
		std::shared_ptr<RayTracer::BVHNode> _bvhRoot;
		std::vector<std::shared_ptr<RayTracer::IPrimitives>> _primitives;
		std::vector<std::shared_ptr<RayTracer::ILights>> _lights;
		std::shared_ptr<RayTracer::SFML> _SFMLWindow = nullptr;

	public:
		Simulation(const std::string &scene_file, bool sfml);

		void startSimulation(void);
		std::vector<std::vector<RayTracer::Color>> initializePixelBuffer(int width, int height);

		void launchRenderThreads(
		    std::vector<std::vector<RayTracer::Color>>& pixels,
		    const RayTracer::Camera& cam,
		    int width, int height);

		template <typename UpdateFn, typename NotifyFn>
		void startWorkerThreads(
		    std::vector<std::vector<RayTracer::Color>>& pixels,
		    const RayTracer::Camera& cam,
		    int width, int height,
		    UpdateFn updateImageFn, NotifyFn notifyFn);


		RayTracer::Color computePixelColor(
		    const RayTracer::Camera& cam,
		    int x, int y, int width, int height, RayTracer::HitRecord &closestHit);

		std::string ConvertColorToString(const RayTracer::Color &color);
		sf::Color toSFColor(const RayTracer::Color& color);
		void writeColorsToPPM(const std::vector<std::vector<RayTracer::Color>> &pixels, double width, double height);
	protected:
	};
}