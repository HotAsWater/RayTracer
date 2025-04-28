#pragma once

#include "ALights.hpp"
#include "../math/Point3D.hpp"

namespace RayTracer
{
	class Point : public ALights {
	private:
		Math::Point3D _origin;
	    double _constant;
	    double _linear;
	    double _quadratic;
	public:
		Point(const Math::Vec3 &color, const Math::Point3D &origin, double constant, double linear, double quadratic);
		Point(const libconfig::Setting& setting);

		Math::Vec3 computeLightContribution(const RayTracer::HitRecord &hitRecord, const std::vector<std::shared_ptr<IPrimitives>>& primitives) const override;
	protected:
	};
}