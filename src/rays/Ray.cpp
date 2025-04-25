#include "Ray.hpp"

namespace RayTracer
{
	Ray::Ray(const Math::Point3D &origin, const Math::Vec3 &direction)
	: _origin(origin), _direction(direction) {};

	Math::Point3D Ray::getOrigin(void) const
	{
		return _origin;
	}

	Math::Vec3 Ray::getDirection(void) const
	{
		return _direction;
	}

	void Ray::setOrigin(const Math::Point3D &origin)
	{
		_origin = origin;
	}

	void Ray::setDirection(const Math::Vec3 &direction)
	{
		_direction = direction;
	}

	Math::Point3D Ray::pointForT(double t) const
	{
		return (Math::Point3D) {_origin + _direction * t};
	}
}