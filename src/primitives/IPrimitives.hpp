#pragma once

#include "../math/MathInclude.hpp"
#include "../material/Material.hpp"
#include "../raytracer/Ray.hpp"

namespace RayTracer
{
	class IPrimitives {
	public:
		virtual ~IPrimitives() = default;

		virtual bool hit(const Ray &ray) const = 0; // change the return value to a class stocking all info needed
	};
}
