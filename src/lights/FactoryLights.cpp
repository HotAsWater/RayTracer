#include "FactoryLights.hpp"

namespace RayTracer
{
	std::shared_ptr<ILights> FactoryLight::createLights(const std::string &lightType, const libconfig::Setting& setting)
	{
		if (lightType == "point") {
			return std::make_shared<RayTracer::Point> (setting);
		}
		if (lightType == "directional") {
			return std::make_shared<RayTracer::Directional> (setting);
		}
		if (lightType == "ambiant") {
			return std::make_shared<RayTracer::Ambiant> (setting);
		}
		return nullptr;
	}
}