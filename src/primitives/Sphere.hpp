#pragma once

#include "APrimitives.hpp"

extern "C"
{
	namespace RayTracer
	{
		class Sphere : public APrimitives {
		private:
			double _radius;
		public:
			Sphere(const Math::Point3D &origin, const RayTracer::Material &material, double radius);
			Sphere(const libconfig::Setting& setting);

			bool hit(const Ray &ray, RayTracer::HitRecord &hitRecord) const override;
		protected:
		};
	}
}