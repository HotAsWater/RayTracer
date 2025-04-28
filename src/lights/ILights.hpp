#pragma once

#include "../math/Vector3D.hpp"
#include "../material/Color.hpp"
#include "../rays/HitRecord.hpp"

#include <libconfig.h++>
#include "../utils/Utils.hpp"

namespace RayTracer
{
	class ILights {
	private:
	public:
		virtual ~ILights() = default;

		virtual Math::Vec3 computeLightContribution(const RayTracer::HitRecord &hitRecord, const std::vector<std::shared_ptr<IPrimitives>>& primitives) const = 0;
		virtual Math::Vec3 computeLightContribution(void) const = 0;
	protected:
	};
}