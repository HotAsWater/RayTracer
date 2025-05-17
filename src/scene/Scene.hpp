#pragma once

#include "BVHPrimitivesBuilder.hpp"

#include "../vision/Camera.hpp"
#include "../primitives/FactoryPrimitives.hpp"
#include "../lights/FactoryLights.hpp"

#include "../primitives/APrimitives.hpp"
#include "../lights/ALights.hpp"

#include "../utils/DynamicPlugins.hpp"

#include <unordered_set>

namespace RayTracer
{
	class Scene {
	private:
		RayTracer::Camera _camera;
		std::unordered_set<std::string> _loadedScenes;
		
		std::shared_ptr<RayTracer::BVHNode> _bvhRoot;
		std::vector<std::shared_ptr<IPrimitives>> _primitivesRaw;

		std::vector<std::shared_ptr<RayTracer::ILights>> _lights;

		void parsePrimitivesFromCfg(const libconfig::Setting& primitives);
		void parseLightsFromCfg(const libconfig::Setting& lights);
		void parseImportsFromCfg(const libconfig::Setting& imports);

		void parsePrimitivesFromCfg(const libconfig::Setting& primitives, const Math::Point3D &origin, const  Math::Vec3 &rotation);
		// void parseLightsFromCfg(const libconfig::Setting& lights, const Math::Point3D &origin, const  Math::Vec3 &rotation);

		void loadPrimitivesPlugins(void);
		void loadLightsPlugins(void);
	public:
		class SceneError : public RayTracer::RayTracerError {
		public:
			explicit SceneError(const std::string& message);
		};

		Scene() = default;

		void createSceneFromFile(const std::string &scene_file);

		std::shared_ptr<RayTracer::BVHNode> getBVHTree(void) const;
		std::vector<std::shared_ptr<RayTracer::IPrimitives>> getPrimitives(void) const;
		std::vector<std::shared_ptr<RayTracer::ILights>> getLights(void) const;
		RayTracer::Camera getCamera(void) const;
	protected:
	};
}