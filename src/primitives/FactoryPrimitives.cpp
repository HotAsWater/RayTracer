#include "FactoryPrimitives.hpp"

namespace RayTracer
{
	std::shared_ptr<IPrimitives> FactoryPrim::createPrimitive(const std::string &primType, const libconfig::Setting& setting)
	{
		if (primType == "sphere") {
			return std::make_shared<RayTracer::Sphere> (setting);
		}
		if (primType == "plane") {
			return std::make_shared<RayTracer::Plane> (setting);
		}
		return nullptr;
	}
}