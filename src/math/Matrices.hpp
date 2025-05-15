#pragma once

namespace Math
{
	class Vec3;
	class Point3D;

	class MatrciesMethods {
	private:
	public:
		static Math::Vec3 rotateVector(const Math::Vec3 &v, const Math::Vec3 &rotation);
		static Math::Point3D rotateVector(const Math::Point3D &v, const Math::Vec3 &rotation);
	protected:
	};
}
