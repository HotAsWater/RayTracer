#include "FactoryPrimitives.hpp"

namespace RayTracer
{
	static std::map<std::string, std::shared_ptr<RayTracer::IPrimitives>(*)(const libconfig::Setting &)> primitives;

	std::shared_ptr<RayTracer::IPrimitives> FactoryPrim::createPrimitive(const std::string &primType, const libconfig::Setting &setting)
	{
		auto factory = primitives[primType];
		if (factory) {
			return factory(setting);
		}
		throw FactoryPrimError("Unknown Primitive");
	}

	bool FactoryPrim::registerPrimitive(const std::string& primType, std::shared_ptr<RayTracer::IPrimitives>(*function)(const libconfig::Setting &))
	{
		primitives[primType] = function;
		return true;
	}

	FactoryPrim::FactoryPrimError::FactoryPrimError(const std::string &message): RayTracer::RayTracerError("FactoryPrimError: " + message) {}
}
