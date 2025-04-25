#include "Camera.hpp"

namespace RayTracer
{
	Camera::Camera(const Math::Point3D &origin, double fov, double aspect_ratio)
    : _origin(origin), _fov(fov), _aspect_ratio(aspect_ratio)
    {
        double theta = _fov * M_PI / 180.0;
        double half_height = tan(theta / 2.0);
        double half_width = _aspect_ratio * half_height;

        Math::Vec3 _horizontal = Math::Vec3(2 * half_width, 0.0, 0.0);
        Math::Vec3 _vertical = Math::Vec3(0.0, 2 * half_height, 0.0);
        Math::Vec3 _forward = Math::Vec3(0.0, 0.0, 1.0);
        Math::Point3D _lower_left_corner = _origin + ((_horizontal / 2) * -1) + ((_vertical / 2) * -1) + _forward;
        _screen = (Math::Rectangle3D) {_lower_left_corner,_horizontal, _vertical};
    }

    RayTracer::Ray Camera::ray(double u, double v) {
        return RayTracer::Ray(_origin, (_screen.pointAt(u, v) - _origin).normalize());
    }
}
