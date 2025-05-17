#pragma once

#include "APrimitives.hpp"

namespace RayTracer
{
	class Sphere : public APrimitives {
	private:
		double _radius;
	public:
		Sphere(const Math::Point3D &origin, const Math::Vec3 &direction, const Math::Vec3 &rotation, const RayTracer::Material &material, double radius);
		Sphere(const libconfig::Setting& setting);

		bool hit(const Ray &ray, RayTracer::HitRecord &hitRecord) const override;
		bool createBBox(void) override;
	protected:
	};
}
