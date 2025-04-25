#include "Sphere.hpp"

namespace RayTracer
{
	Sphere::Sphere(const Math::Point3D &origin, const RayTracer::Material &material, double radius)
	: APrimitives(origin, material), _radius(radius)
	{
		if (radius <= 0.0f) {
    		throw std::invalid_argument("Sphere radius must be positive");
		}
	}

	bool Sphere::hit(const Ray &ray, RayTracer::HitRecord &hitRecord) const {
        Math::Vec3 oc = ray.getOrigin() - _origin;
        double a = ray.getDirection().dot(ray.getDirection());
        double b = oc.dot(ray.getDirection()) * 2;
        double c = oc.dot(oc) - _radius * _radius;

        double discriminant = b * b - a * c * 4;
        if (discriminant > 0) {
		    double t1 = (-b - std::sqrt(discriminant)) / (2 * a);
		    // double t2 = (-b + std::sqrt(discriminant)) / (2 * a);

		    hitRecord.setT(t1);
		    hitRecord.setHitPoint(ray.pointForT(t1));
		    hitRecord.setMaterial(_material);
		    hitRecord.setFaceNormal(ray, (hitRecord.getHitPoint() - _origin).normalize());
		   	return true;
		}
		return false;
    }
}