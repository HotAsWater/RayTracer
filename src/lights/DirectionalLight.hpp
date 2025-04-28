#pragma once

#include "ALights.hpp"
#include "../math/Point3D.hpp"

namespace RayTracer
{
	class Directional : public ALights {
	private:
		Math::Vec3 _direction;
	public:
		Directional(const Math::Vec3 &color, const Math::Vec3 &direction);
		Directional(const libconfig::Setting& setting);

		Math::Vec3 computeLightContribution(const RayTracer::HitRecord &hitRecord, const std::vector<std::shared_ptr<IPrimitives>> &primitives) const override;
	protected:
	};
}