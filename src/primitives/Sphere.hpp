#pragma once

#include "APrimitives.hpp"

namespace RayTracer
{
	class Sphere : public APrimitives {
	private:
		double _radius;
	public:
		Sphere(const Math::Point3D &origin, const RayTracer::Material &material, double radius);

		bool hit(const Ray &ray) const override;
	protected:
	};
}