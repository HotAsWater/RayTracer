#pragma once

#include "Vector3D.hpp"
#include "Point3D.hpp"

namespace Math
{
	class Rectangle3D {
	private:
        Math::Point3D _lower_left_corner;
		Math::Vec3 _horizontal;
        Math::Vec3 _vertical;
	public:
		Rectangle3D() = default;
		Rectangle3D(const Math::Point3D &left_corner, const Math::Vec3 &_horizontal, const Math::Vec3 &vertical);
		Rectangle3D(const Rectangle3D &rect);

		Math::Point3D pointAt(double u, double v) const;

		Rectangle3D& operator=(const Rectangle3D& other);
	protected:
	};
}
