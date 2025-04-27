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

		virtual Math::Vec3 computeLightContribution(const RayTracer::HitRecord &hitRecord) const = 0; // change the return value to a class stocking all info needed or params
	protected:
	};
}