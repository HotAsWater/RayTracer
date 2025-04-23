#include "Plane.hpp"

namespace RayTracer
{
	Plane::Plane(const Math::Point3D &origin, const RayTracer::Material &material, const Math::Vec3 &normal)
	: APrimitives(origin, material), _normal(normal.normalize()) {}

	bool Plane::hit(const Ray &ray) const
	{
		float denom = _normal.dot(ray.getDirection());
		if (fabs(denom) > 1e-6f) {
		    Math::Vec3 p0l0 = _origin - ray.getOrigin();
		    float t = _normal.dot(p0l0) / denom;
		    return (t >= 0);
		    // hitPoint = ray.getOrigin() + ray.getDirection() * t;
		}
		return false;
	}
}