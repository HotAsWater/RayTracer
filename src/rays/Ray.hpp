#pragma once

#include "../math/MathInclude.hpp"

namespace RayTracer
{
	class Ray {
	private:
		Math::Point3D _origin;
		Math::Vec3 _direction;
	public:
		Ray() = default;
		Ray(const Math::Point3D &origin, const Math::Vec3 &direction);

		Math::Point3D getOrigin(void) const;
		Math::Vec3 getDirection(void) const;

		void setOrigin(const Math::Point3D &origin);
		void setDirection(const Math::Vec3 &direction);

		Math::Point3D pointForT(double t) const;
	protected:
	};
}