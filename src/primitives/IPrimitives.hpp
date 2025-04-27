#pragma once

#include "../math/MathInclude.hpp"
#include "../material/Material.hpp"
#include "../rays/Ray.hpp"
#include "../rays/HitRecord.hpp"

#include <libconfig.h++>
#include "../utils/Utils.hpp"

namespace RayTracer
{
	class IPrimitives {
	public:
		virtual ~IPrimitives() = default;

		virtual bool hit(const Ray &ray, RayTracer::HitRecord &hitRecord) const = 0; // change the return value to a class stocking all info needed
	};
}
