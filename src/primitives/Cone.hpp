#pragma once

#include "APrimitives.hpp"
#include "Disk.hpp"

namespace RayTracer
{
	class Cone : public APrimitives {
	private:
		double _radius;
		double _maxT;
		RayTracer::Disk _originDisk;
		bool _isInfinite;
	public:
		Cone(const Math::Point3D &origin, const Math::Vec3 &rotation, const RayTracer::Material &material, double radius, Math::Vec3 direction, double maxT, bool isInfinite);
		Cone(const libconfig::Setting& setting);

		bool hit(const Ray &ray, RayTracer::HitRecord &hitRecord) const override;
		bool createBBox(void) override;
	protected:
	};
}
