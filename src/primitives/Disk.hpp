#pragma once

#include "APrimitives.hpp"

extern "C"
{
	namespace RayTracer
	{
		class Disk : public APrimitives {
		private:
			double _radius;
			Math::Vec3 _normal;
		public:
			Disk() = default;
			Disk(const Math::Point3D &origin, const RayTracer::Material &material, double radius, Math::Vec3 normal);
			Disk(const libconfig::Setting& setting);

			bool hit(const Ray &ray, RayTracer::HitRecord &hitRecord) const override;
		protected:
		};
	}
}