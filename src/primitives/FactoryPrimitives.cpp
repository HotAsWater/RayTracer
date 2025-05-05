#include "FactoryPrimitives.hpp"

namespace RayTracer
{
	std::shared_ptr<IPrimitives> FactoryPrim::createPrimitive(const std::string &primType, const libconfig::Setting& setting)
	{
		if (primType == "sphere") {
			return std::make_shared<RayTracer::Sphere> (setting);
		} else if (primType == "plane") {
			return std::make_shared<RayTracer::Plane> (setting);
		} else if (primType == "cylinder") {
			return std::make_shared<RayTracer::Cylinder> (setting);
		} else if (primType == "disk") {
			return std::make_shared<RayTracer::Disk> (setting);
		}
		return nullptr;
	}
}
