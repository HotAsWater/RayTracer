#pragma once

#include "APrimitives.hpp"

extern "C"
{
	namespace RayTracer
	{
		class Plane : public APrimitives {
		private:
			Math::Vec3 _normal;
		public:
			Plane(const Math::Point3D &origin, const RayTracer::Material &material, const Math::Vec3 &normal);
			Plane(const libconfig::Setting& setting);

			bool hit(const Ray &ray, RayTracer::HitRecord &hitRecordy) const override;
		protected:
		};
	}
}