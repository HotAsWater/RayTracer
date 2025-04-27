#pragma once

#include "../math/MathInclude.hpp"
#include "../rays/Ray.hpp"

#include <cmath>
#include <libconfig.h++>
#include "../utils/Utils.hpp"

namespace RayTracer
{
	class Camera {
	private:
		Math::Point3D _origin;
		// Math::Vec3 _rotation;
		Math::Rectangle3D _screen;
		void createCameraScreen(void);

		double _width;
		double _height;

		double _fov;

	public:
		Camera() = default;
		Camera(const Math::Point3D &origin, double width, double height, double fov);
		Camera(const libconfig::Setting& camera);

		RayTracer::Ray ray(double u, double v);

		double getWidth(void) const;
		double getHeight(void) const;
	protected:
	};
}
