#include "Sphere.hpp"

namespace RayTracer
{
	Sphere::Sphere(const Math::Point3D &origin, const RayTracer::Material &material, double radius)
	:APrimitives(origin, material), _radius(radius)
	{
		if (radius <= 0.0f) {
    		throw std::invalid_argument("Sphere radius must be positive");
		}
	}

	bool Sphere::hit(const Ray &ray) const {
        Math::Vec3 oc = ray.getOrigin() - _origin;
        double a = ray.getDirection().dot(ray.getDirection());
        double half_b = oc.dot(ray.getDirection());
        double c = oc.dot(oc) - _radius * _radius;

        double discriminant = half_b * half_b - a * c;
        return discriminant < 0 ? false : true;
    }
}