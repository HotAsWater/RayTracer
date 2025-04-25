#pragma once

#include "../math/MathInclude.hpp"
#include "../material/Material.hpp"
#include "../raytracer/Ray.hpp"
#include "../raytracer/HitRecord.hpp"

namespace RayTracer
{
	class IPrimitives {
	public:
		virtual ~IPrimitives() = default;

		virtual bool hit(const Ray &ray, RayTracer::HitRecord &hitRecord) const = 0; // change the return value to a class stocking all info needed
	};
}
