#pragma once

#include "../math/MathInclude.hpp"
#include "../raytracer/Ray.hpp"
#include <cmath>

namespace RayTracer
{
	class Camera {
	private:
		Math::Point3D _origin;
		// Math::Vec3 _rotation;
		Math::Rectangle3D _screen;
		double _fov;
		double _aspect_ratio;
	public:
		Camera() = default;
		Camera(const Math::Point3D &origin, double fov, double aspect_ratio);
		
		RayTracer::Ray ray(double u, double v);
	protected:
	};
}
