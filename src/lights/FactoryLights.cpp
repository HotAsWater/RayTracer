#include "FactoryLights.hpp"

namespace RayTracer
{
	static std::map<std::string, std::shared_ptr<RayTracer::ILights>(*)(const libconfig::Setting &)> lights;

	std::shared_ptr<ILights> FactoryLight::createLights(const std::string &lightType, const libconfig::Setting& setting)
	{
		auto factory = lights[lightType];
		if (factory) {
			return factory(setting);
		}
		throw FactoryLightError("Unknown Light");
	}

	bool FactoryLight::registerLight(const std::string& lightType, std::shared_ptr<RayTracer::ILights>(*function)(const libconfig::Setting &))
	{
		lights[lightType] = function;
		return true;
	}

	FactoryLight::FactoryLightError::FactoryLightError(const std::string &message): RayTracer::RayTracerError("FactoryLightError: " + message) {}
}