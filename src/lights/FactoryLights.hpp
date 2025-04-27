#pragma once

#include "PointLight.hpp"
#include "DirectionalLight.hpp"
#include "AmbiantLight.hpp"

namespace RayTracer
{
	class FactoryLight {
	public:
		static std::shared_ptr<ILights> createLights(const std::string &primType, const libconfig::Setting& setting);
	};
}