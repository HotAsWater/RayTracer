#pragma once

#include "APrimitives.hpp"
#include "Disk.hpp"

extern "C"
{
	namespace RayTracer
	{
		class Cylinder : public APrimitives {
		private:
			double _radius;
			Math::Vec3 _direction;
			double _maxT;
			RayTracer::Disk _originDisk;
			RayTracer::Disk _endDisk;
			bool _isInfinite;
		public:
			Cylinder(const Math::Point3D &origin, const RayTracer::Material &material, double radius, Math::Vec3 direction, double maxT, bool isInfinite);
			Cylinder(const libconfig::Setting& setting);

			bool hit(const Ray &ray, RayTracer::HitRecord &hitRecord) const override;
		protected:
		};
	}
}