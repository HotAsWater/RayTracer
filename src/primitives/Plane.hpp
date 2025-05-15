#pragma once

#include "APrimitives.hpp"

namespace RayTracer
{
	class Plane : public APrimitives {
	private:
		Math::Vec3 _normal;
	public:
		Plane(const Math::Point3D &origin, const Math::Vec3 &rotation, const RayTracer::Material &material, const Math::Vec3 &normal);
		Plane(const libconfig::Setting& setting);

		bool hit(const Ray &ray, RayTracer::HitRecord &hitRecordy) const override;
	protected:
	};
}
