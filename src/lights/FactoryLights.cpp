#include "FactoryLights.hpp"

namespace RayTracer
{
	std::map<std::string, std::shared_ptr<RayTracer::ILights>(*)(const libconfig::Setting &)> RayTracer::FactoryLight::lightsMap;

	std::shared_ptr<ILights> FactoryLight::createLights(const std::string &lightType, const libconfig::Setting& setting)
	{
		auto factory = lightsMap[lightType];
		if (factory) {
			return factory(setting);
		}
		throw FactoryLightError("Unknown Light");
	}

	bool FactoryLight::registerLight(const std::string& lightType, std::shared_ptr<RayTracer::ILights>(*function)(const libconfig::Setting &))
	{
		lightsMap[lightType] = function;
		return true;
	}

	FactoryLight::FactoryLightError::FactoryLightError(const std::string &message): RayTracer::RayTracerError("FactoryLightError: " + message) {}
}