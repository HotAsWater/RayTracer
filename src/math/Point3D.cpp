#include "Point3D.hpp"
#include "Vector3D.hpp"

namespace Math
{
	Point3D::Point3D(double x, double y, double z)
	: _x(x), _y(y), _z(z) {}

	Point3D::Point3D(const Point3D &point)
	{
		_x = point._x;
		_y = point._y;
		_z = point._z;
	}

	double Point3D::getX() const {return _x;}
    double Point3D::getY() const {return _y;}
    double Point3D::getZ() const {return _z;}

    void Point3D::setX(double x) {_x = x;}
    void Point3D::setY(double y) {_y = y;}
    void Point3D::setZ(double z) {_z = z;}

    double Point3D::dot(const Vec3 &other) const
    {
    	return _x * other.getX() + _y * other.getY() + _z * other.getZ();
    }
	
	double Point3D::dot(const Point3D &other) const
	{
		return _x * other._z + _y * other._y + _z * other._z;
	}

	double Point3D::operator[](int i) const {
	    if (i == 0) return _x;
	    if (i == 1) return _y;
	    return _z;
	}

	Point3D Point3D::operator+(const Vec3& other) const
	{
		return Point3D(_x + other.getX(), _y + other.getY(), _z + other.getZ());
	}

	Vec3 Point3D::operator-(const Point3D& other) const
	{
		return Vec3(_x - other._x, _y - other._y, _z - other._z);
	}

	Vec3 Point3D::operator-(const Vec3& other) const
	{
		return Vec3(_x - other.getX(), _y - other.getY(), _z - other.getZ());
	}

	Point3D& Point3D::operator=(const Point3D& other)
	{
		if (this != &other) {
			_x = other._x;
			_y = other._y;
			_z = other._z;
		}
		return *this;
	}
}
