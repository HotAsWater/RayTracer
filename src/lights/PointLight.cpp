#include "PointLight.hpp"
#include "../primitives/IPrimitives.hpp"

namespace RayTracer
{
	Point::Point(const Math::Vec3 &color, const Math::Point3D &origin, double constant, double linear, double quadratic)
	: ALights(color), _origin(origin), _constant(constant), _linear(linear), _quadratic(quadratic) {}

	Point::Point(const libconfig::Setting& setting)
	{
		const auto &color = setting["rgb"];
		const auto &origin = setting["origin"];

        _origin = (Math::Point3D) {Utils::Util::readSettingAsDouble(origin["x"]),
					Utils::Util::readSettingAsDouble(origin["y"]),
					Utils::Util::readSettingAsDouble(origin["z"])};


        _color = (Math::Vec3) {Utils::Util::readSettingAsDouble(color["r"]),
				Utils::Util::readSettingAsDouble(color["g"]),
				Utils::Util::readSettingAsDouble(color["b"])};

		_constant = Utils::Util::readSettingAsDouble(setting["constant"]);
		_linear = Utils::Util::readSettingAsDouble(setting["linear"]);
		_quadratic = Utils::Util::readSettingAsDouble(setting["quadratic"]);

		if (_constant + _linear + _quadratic == 0) {
			throw ALights::LightsError("All values at 0 will result in division by 0");
		}
	}

	Math::Vec3 Point::computeLightContribution(const RayTracer::HitRecord &hitRecord, const std::vector<std::shared_ptr<IPrimitives>>& primitives) const
	{
		RayTracer::Ray shadowRay(hitRecord.getHitPoint(), (_origin - hitRecord.getHitPoint()));
						
		RayTracer::HitRecord primHit;
		for (const auto &prim : primitives) {
			if (prim.get() == hitRecord.getHitObject()) { continue; }
			if (prim->hit(shadowRay, primHit) && primHit.getT() < 1 && primHit.getT() > 0.0000001) {
				return (Math::Vec3) {0,0,0};
			}
		}

		Math::Vec3 lightDir = (_origin - hitRecord.getHitPoint()).normalize();
	    double diffuse = std::max((double) {0.0}, hitRecord.getNormal().dot(lightDir));
	    double distance = (_origin - hitRecord.getHitPoint()).getLength();
	    double attenuation = 1.0f / (_constant + _linear * distance + _quadratic * distance * distance);

	    return _color * diffuse * attenuation;
	}
}

extern "C" std::shared_ptr<RayTracer::ILights> make_point_light(const libconfig::Setting& setting) {
		return std::make_shared<RayTracer::Point> (setting);
}
