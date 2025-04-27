#include "AmbiantLight.hpp"

namespace RayTracer
{
	Ambiant::Ambiant(const Math::Vec3 &color, double ambiant)
	: ALights(color), _ambiant(ambiant) {}

	Ambiant::Ambiant(const libconfig::Setting& setting)
	{
		const auto &color = setting["rgb"];
		const auto &direction = setting["direction"];

        _color = (Math::Vec3) {Utils::readSettingAsDouble(color["r"]),
				Utils::readSettingAsDouble(color["g"]),
				Utils::readSettingAsDouble(color["b"])};

        _ambiant = Utils::readSettingAsDouble(direction["power"]);
	}

	Math::Vec3 Ambiant::computeLightContribution(const RayTracer::HitRecord &hitRecord) const
	{
		return _color * _ambiant + (0 * hitRecord.getT());
	}
}
