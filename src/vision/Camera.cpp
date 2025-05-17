#include "Camera.hpp"

namespace RayTracer
{
	Camera::Camera(const Math::Point3D &origin, double width, double height, double fov)
    : _origin(origin), _width(width), _height(height), _fov(fov)
    {
        createCameraScreen();
    }

    Camera::Camera(const libconfig::Setting& camera)
    {
        const auto &setOrigin = camera["origin"];
        const auto &setRotation = camera["rotation"];
        const auto &resolution = camera["resolution"];

        _origin = (Math::Point3D) {Utils::Util::readSettingAsDouble(setOrigin["x"]),
                Utils::Util::readSettingAsDouble(setOrigin["y"]),
                Utils::Util::readSettingAsDouble(setOrigin["z"])};

        _rotation = (Math::Vec3) {Utils::Util::readSettingAsDouble(setRotation["x"]),
                Utils::Util::readSettingAsDouble(setRotation["y"]),
                Utils::Util::readSettingAsDouble(setRotation["z"])};

        _width = Utils::Util::readSettingAsDouble(resolution["width"]);
        _height = Utils::Util::readSettingAsDouble(resolution["height"]);
        _fov = Utils::Util::readSettingAsDouble(camera["fov"]);

        createCameraScreen();
    }

    void Camera::createCameraScreen(void)
    {
        double theta = _fov * M_PI / 180.0;
        double half_height = tan(theta / 2.0);
        double half_width = (_width / _height) * half_height;

        Math::Vec3 _horizontal = Math::MatrciesMethods::rotateVector(Math::Vec3(2 * half_width, 0.0, 0.0), _rotation);
        Math::Vec3 _vertical = Math::MatrciesMethods::rotateVector(Math::Vec3(0.0, 2 * half_height, 0.0), _rotation);
        Math::Vec3 _forward = Math::MatrciesMethods::rotateVector(Math::Vec3(0.0, 0.0, 1.0), _rotation);

        Math::Point3D _lower_left_corner = _origin + ((_horizontal / 2) * -1) + ((_vertical / 2) * -1) + _forward;
        
        _screen = (Math::Rectangle3D) {_lower_left_corner,_horizontal, _vertical};
    }

    RayTracer::Ray Camera::ray(double u, double v) const {
        return RayTracer::Ray(_origin, (_screen.pointAt(u, v) - _origin).normalize());
    }

    double Camera::getWidth(void) const { return _width; }

    double Camera::getHeight(void) const { return _height; }
}
