#include "Vector3D.hpp"
#include "Point3D.hpp"

namespace Math
{
	Vec3::Vec3(double x, double y, double z)
	: _x(x), _y(y), _z(z) {}

	Vec3::Vec3(const Vec3 &vector)
	{
		_x = vector._x;
		_y = vector._y;
		_z = vector._z;
	}

	Vec3::Vec3(const Point3D &point)
	{
		_x = point.getX();
		_y = point.getY();
		_z = point.getZ();
	}

	Vec3::Vec3(const double &value)
	{
		_x = value;
		_y = value;
		_z = value;
	}

	double Vec3::getX() const { return _x; }
    double Vec3::getY() const { return _y; }
    double Vec3::getZ() const { return _z; }

    void Vec3::setX(double x) { _x = x; }
    void Vec3::setY(double y) { _y = y; }
    void Vec3::setZ(double z) { _z = z; }

	double Vec3::getLength(void) const
	{
		return std::sqrt(_x * _x + _y * _y + _z * _z);
	}

	double Vec3::lengthSquared(void) const
	{
		return (_x * _x + _y * _y + _z * _z);
	}

	double Vec3::dot(const Vec3& other) const
	{
	    return _x * other._x + _y * other._y + _z * other._z;
	}

	double Vec3::dot(const Point3D &other) const
	{
		return _x * other.getX() + _y * other.getY() + _z * other.getZ();
	}

	Vec3 Vec3::getReverse(void) const
	{
		return (Vec3) {-_x, -_y, -_z};
	}

	Vec3 Vec3::normalize(void) const
	{
		double length = getLength();
		return (Vec3) {_x / length, _y / length, _z / length};
	}

	double Vec3::operator[](int i) const {
	    if (i == 0) return _x;
	    if (i == 1) return _y;
	    return _z;
	}

	Vec3 Vec3::operator*(const double& value) const
	{
		return Vec3(_x * value, _y * value, _z * value);
	}

	Vec3& Vec3::operator*=(const double& value)
	{
		_x *= value;
		_y *= value;
		_z *= value;
		return *this;
	}

	Vec3 Vec3::operator/(const double& value) const
	{
		if (value == 0.0)
			throw std::runtime_error("Division by zero in Vec3");
		return Vec3(_x / value, _y / value, _z / value);
	}

	Vec3& Vec3::operator/=(const double& value)
	{
		_x /= value;
		_y /= value;
		_z /= value;
		return *this;
	}

	Vec3 Vec3::operator+(const Vec3& other) const
	{
		return Vec3(_x + other._x, _y + other._y, _z + other._z);
	}

	Vec3& Vec3::operator+=(const Vec3& other)
	{
		_x += other._x;
		_y += other._y;
		_z += other._z;
		return *this;
	}
	
	Vec3 Vec3::operator-() const
	{
		return Vec3(_x * -1, _y * -1, _z * -1);
	}

	Vec3 Vec3::operator-(const Vec3& other) const
	{
		return Vec3(_x - other._x, _y - other._y, _z - other._z);
	}

	Vec3& Vec3::operator-=(const Vec3& other)
	{
		_x -= other._x;
		_y -= other._y;
		_z -= other._z;
		return *this;
	}

	Vec3 Vec3::operator*(const Vec3& other) const
	{
		return Vec3(_x * other._x, _y * other._y, _z * other._z);
	}

	Vec3& Vec3::operator*=(const Vec3& other)
	{
		_x *= other._x;
		_y *= other._y;
		_z *= other._z;
		return *this;
	}

	Vec3 Vec3::operator/(const Vec3& other) const
	{
		if (other._x == 0 || other._y == 0 || other._z == 0)
			throw std::runtime_error("Division by zero in Vec3 components");
		return Vec3(_x / other._x, _y / other._y, _z / other._z);
	}

	Vec3& Vec3::operator/=(const Vec3& other)
	{
		_x /= other._x;
		_y /= other._y;
		_z /= other._z;
		return *this;
	}

	Vec3& Vec3::operator=(const Vec3& other)
	{
		if (this != &other) {
			_x = other._x;
			_y = other._y;
			_z = other._z;
		}
		return *this;
	}
}
