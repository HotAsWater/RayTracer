#pragma once

#include "vision/Camera.hpp"
#include "primitives/Sphere.hpp"
#include "primitives/Plane.hpp"
#include "primitives/Plane.hpp"
#include "lights/AmbiantLight.hpp"
#include "lights/PointLight.hpp"
#include "lights/DirectionalLight.hpp"

namespace RayTracer
{
	class Scene {
	private:
		RayTracer::Camera _camera;
		std::vector<std::shared_ptr<RayTracer::IPrimitives>> _primitives;
		std::vector<std::shared_ptr<RayTracer::ILights>> _lights;
	public:
		Scene();

		void createSceneFromFile(const std::string &scene_file);

		std::vector<std::shared_ptr<RayTracer::IPrimitives>> getPrimitives(void);
		std::vector<std::shared_ptr<RayTracer::ILights>> getLights(void);
		RayTracer::Camera getCamera(void);
	protected:
	};
}