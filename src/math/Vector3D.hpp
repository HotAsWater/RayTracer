#pragma once

#include <iostream>
#include <math.h>

namespace Math
{
	class Point3D;

	class Vec3 {
	private:
		double _x;
		double _y;
		double _z;
	public:

		Vec3(double x = 0.0, double y = 0.0, double z = 0.0);
		Vec3(const Vec3 &vector);
		Vec3(const Point3D &point);
		Vec3(const double &value);

		double getX() const;
	    double getY() const;
	    double getZ() const;

	    void setX(double x);
	    void setY(double y);
	    void setZ(double z);

		double getLength(void) const;
		double lengthSquared(void) const;
		double dot(const Vec3 &other) const;
		double dot(const Point3D &other) const;
		Vec3 getReverse(void) const;

		Vec3 normalize(void) const;

		double operator[](int i) const;

		Vec3 operator*(const double &value) const;
		Vec3 &operator*=(const double &value);

		Vec3 operator/(const double &value) const;
		Vec3 &operator/=(const double &value);

		Vec3 operator+(const Vec3 &other) const;
		Vec3 &operator+=(const Vec3 &other);

		Vec3 operator-() const;
		Vec3 operator-(const Vec3 &other) const;
		Vec3 &operator-=(const Vec3 &other);

		Vec3 operator*(const Vec3 &other) const;
		Vec3 &operator*=(const Vec3 &other);

		Vec3 operator/(const Vec3 &other) const;
		Vec3 &operator/=(const Vec3 &other);

		Vec3 &operator=(const Vec3 &other);
	protected:
	};
}
