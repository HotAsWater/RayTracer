#include "Rectangle3D.hpp"

namespace Math
{
	Rectangle3D::Rectangle3D(const Math::Point3D &left_corner, const Math::Vec3 &_horizontal, const Math::Vec3 &vertical)
    : _lower_left_corner(left_corner), _horizontal(_horizontal), _vertical(vertical) {}

    Rectangle3D::Rectangle3D(const Rectangle3D &rect)
    {
        _lower_left_corner = rect._lower_left_corner;
        _horizontal = rect._horizontal;
        _vertical = rect._vertical;
    }

    Point3D Rectangle3D::pointAt(double u, double v) const
    {
        if (u < 0.0 || u > 1.0 || v < 0.0 || v > 1.0) {
            throw std::out_of_range("u and v must be in [0, 1]");
        }
    	return _lower_left_corner + (_horizontal * u) + (_vertical * v);
    }

    Rectangle3D& Rectangle3D::operator=(const Rectangle3D& other)
    {
        if (this != &other) {
            _lower_left_corner = other._lower_left_corner;
            _horizontal = other._horizontal;
            _vertical = other._vertical;
        }
        return *this;
    }
}