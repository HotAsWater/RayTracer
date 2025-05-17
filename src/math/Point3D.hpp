#pragma once

namespace Math
{
	class Vec3;

	class Point3D {
	private:
		double _x;
		double _y;
		double _z;
	public:
		Point3D(double x = 0.0, double y = 0.0, double z = 0.0);
		Point3D(const Point3D &point);

		double getX() const;
		double getY() const;
		double getZ() const;
		void setX(double x);
		void setY(double y);
		void setZ(double z);

		double dot(const Vec3 &other) const;
		double dot(const Point3D &other) const;

		double operator[](int i) const;

		Point3D operator+(const Vec3& other) const;

		Vec3 operator-(const Point3D& other) const;
		Vec3 operator-(const Vec3& other) const;

		Point3D& operator=(const Point3D& other);
	protected:
	};
}
