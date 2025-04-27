#include "PointLight.hpp"

namespace RayTracer
{
	Point::Point(const Math::Vec3 &color, const Math::Point3D &origin, double constant, double linear, double quadratic)
	: ALights(color), _origin(origin), _constant(constant), _linear(linear), _quadratic(quadratic) {}

	Point::Point(const libconfig::Setting& setting)
	{
		const auto &color = setting["rgb"];
		const auto &origin = setting["origin"];

        _origin = (Math::Point3D) {Utils::readSettingAsDouble(origin["x"]),
					Utils::readSettingAsDouble(origin["y"]),
					Utils::readSettingAsDouble(origin["z"])};


        _color = (Math::Vec3) {Utils::readSettingAsDouble(color["r"]),
				Utils::readSettingAsDouble(color["g"]),
				Utils::readSettingAsDouble(color["b"])};

		_constant = Utils::readSettingAsDouble(setting["constant"]);
		_linear = Utils::readSettingAsDouble(setting["linear"]);
		_quadratic = Utils::readSettingAsDouble(setting["quadratic"]);
	}

	Math::Vec3 Point::computeLightContribution(const RayTracer::HitRecord &hitRecord) const
	{
		Math::Vec3 lightDir = (_origin - hitRecord.getHitPoint()).normalize();
	    double diffuse = std::max((double) {0.0}, hitRecord.getNormal().dot(lightDir));
	    double distance = (_origin - hitRecord.getHitPoint()).getLength();
	    double attenuation = 1.0f / (_constant + _linear * distance + _quadratic * distance * distance);

	    return _color * diffuse * attenuation;
	}
}