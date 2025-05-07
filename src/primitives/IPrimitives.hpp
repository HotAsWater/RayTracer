#pragma once

#include "../math/MathInclude.hpp"
#include "../material/Material.hpp"
#include "../rays/Ray.hpp"
#include "../rays/HitRecord.hpp"
#include "../utils/Utils.hpp"
#include "../error/Error.hpp"

#include <libconfig.h++>

namespace RayTracer
{
	class IPrimitives {
	public:
		virtual ~IPrimitives() = default;

		virtual bool hit(const Ray &ray, RayTracer::HitRecord &hitRecord) const = 0; // change the return value to a class stocking all info needed
	};
}
