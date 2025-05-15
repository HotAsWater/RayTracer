#include "FactoryPrimitives.hpp"

namespace RayTracer
{
	std::map<std::string, std::shared_ptr<RayTracer::IPrimitives>(*)(const libconfig::Setting&)> RayTracer::FactoryPrim::primitivesMap;

	std::shared_ptr<RayTracer::IPrimitives> FactoryPrim::createPrimitive(const std::string &primType, const libconfig::Setting &setting)
	{
		auto factory = primitivesMap[primType];
		if (factory) {
			return factory(setting);
		}
		throw FactoryPrimError("Unknown Primitive");
	}

	bool FactoryPrim::registerPrimitive(const std::string& primType, std::shared_ptr<RayTracer::IPrimitives>(*function)(const libconfig::Setting &))
	{
		primitivesMap[primType] = function;
		return true;
	}

	FactoryPrim::FactoryPrimError::FactoryPrimError(const std::string &message): RayTracer::RayTracerError("FactoryPrimError: " + message) {}
}
