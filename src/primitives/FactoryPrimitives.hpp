#pragma once

#include "../utils/DynamicPlugins.hpp"

namespace RayTracer
{
	class FactoryPrim {
	public:
		static std::shared_ptr<RayTracer::IPrimitives> createPrimitive(const std::string &primType, const libconfig::Setting& setting);
	};
}
