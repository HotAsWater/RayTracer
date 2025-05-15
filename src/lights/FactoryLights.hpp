#pragma once

#include "ILights.hpp"

#include <map>

namespace RayTracer
{
	class FactoryLight {
	public:
		class FactoryLightError : public RayTracer::RayTracerError {
		public:
			explicit FactoryLightError(const std::string& message);
		};

		static std::shared_ptr<ILights> createLights(const std::string &lightType, const libconfig::Setting& setting);
		static bool registerLight(const std::string& lightType, std::shared_ptr<RayTracer::ILights>(*function)(const libconfig::Setting &));

		static std::map<std::string, std::shared_ptr<RayTracer::ILights>(*)(const libconfig::Setting &)> lightsMap;
	};
}