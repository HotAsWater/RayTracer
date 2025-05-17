#pragma once

#include "APrimitives.hpp"

namespace RayTracer
{
	class Disk : public APrimitives {
	private:
		double _radius;
	public:
		Disk() = default;
		Disk(const Math::Point3D &origin, const Math::Vec3 &rotation, const RayTracer::Material &material, double radius, const Math::Vec3 &direction);
		Disk(const libconfig::Setting& setting);

		bool hit(const Ray &ray, RayTracer::HitRecord &hitRecord) const override;
		bool createBBox(void) override;
	protected:
	};
}