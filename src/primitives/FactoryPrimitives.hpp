#pragma once

#include "../utils/DynamicPlugins.hpp"

#include <map>

namespace RayTracer
{
	class FactoryPrim {
	public:
		class FactoryPrimError : public RayTracer::RayTracerError {
		public:
			explicit FactoryPrimError(const std::string& message);
		};

		static std::shared_ptr<RayTracer::IPrimitives> createPrimitive(const std::string &primType, const libconfig::Setting& setting);
		static bool registerPrimitive(const std::string& primType, std::shared_ptr<RayTracer::IPrimitives>(*function)(const libconfig::Setting &));
	};
}
