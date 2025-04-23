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
        Camera(const Math::Point3D &origin, double fov, double aspect_ratio)
        : _origin(origin), _fov(fov), _aspect_ratio(aspect_ratio)
        {
            double theta = _fov * M_PI / 180.0;
            double half_width = tan(theta / 2.0);
            double half_height = half_width * _aspect_ratio;

            Math::Vec3 _horizontal = Math::Vec3(2 * half_width, 0.0, 0.0);
            Math::Vec3 _vertical = Math::Vec3(0.0, 2 * half_height, 0.0);
            Math::Vec3 _forward = Math::Vec3(0.0, 0.0, 1.0);
            Math::Point3D _lower_left_corner = _origin + ((_horizontal / 2) * -1) + ((_vertical / 2) * -1) + _forward;
            // printf("screen horizontal is %.2f %.2f %.2f _vertical is %.2f %.2f %.2f lower corner is %.2f %.2f %.2f\n", _horizontal.getX(), _horizontal.getY(), _horizontal.getZ(), _vertical.getX(), _vertical.getY(), _vertical.getZ(), _lower_left_corner.getX(), _lower_left_corner.getY(), _lower_left_corner.getZ());
            _screen = (Math::Rectangle3D) {_lower_left_corner,_horizontal, _vertical};
        }

        RayTracer::Ray ray(double u, double v) {
            return RayTracer::Ray(_origin, (_screen.pointAt(u, v) - _origin).normalize());
        }
    };
}
