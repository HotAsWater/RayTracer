#pragma once

#include "../vision/Camera.hpp"
#include "../primitives/FactoryPrimitives.hpp"
#include "../lights/FactoryLights.hpp"

#include "../primitives/APrimitives.hpp"
#include "../lights/ALights.hpp"

#include "../utils/DynamicPlugins.hpp"

namespace RayTracer
{
	class Scene {
	private:
		RayTracer::Camera _camera;
		std::vector<std::shared_ptr<RayTracer::IPrimitives>> _primitives;
		std::vector<std::shared_ptr<RayTracer::ILights>> _lights;

		void parsePrimitivesFromCfg(const libconfig::Setting& primitives);
		void parseLightsFromCfg(const libconfig::Setting& lights);

		void loadPrimitivesPlugins(void);
		void loadLightsPlugins(void);
	public:
		class SceneError : public RayTracer::RayTracerError {
		public:
			explicit SceneError(const std::string& message);
		};

		Scene() = default;

		void createSceneFromFile(const std::string &scene_file);

		std::vector<std::shared_ptr<RayTracer::IPrimitives>> getPrimitives(void);
		std::vector<std::shared_ptr<RayTracer::ILights>> getLights(void);
		RayTracer::Camera getCamera(void);
	protected:
	};
}