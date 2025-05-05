#pragma once

#include "Sphere.hpp"
#include "Plane.hpp"
#include "Cylinder.hpp"

namespace RayTracer
{
	class FactoryPrim {
	public:
		static std::shared_ptr<IPrimitives> createPrimitive(const std::string &primType, const libconfig::Setting& setting);
	};
}
