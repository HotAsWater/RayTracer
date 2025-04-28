#include "AmbiantLight.hpp"

namespace RayTracer
{
	Ambiant::Ambiant(const Math::Vec3 &color, double ambiant)
	: ALights(color), _ambiant(ambiant) {}

	Ambiant::Ambiant(const libconfig::Setting& setting)
	{
		const auto &color = setting["rgb"];

        _color = (Math::Vec3) {Utils::readSettingAsDouble(color["r"]),
				Utils::readSettingAsDouble(color["g"]),
				Utils::readSettingAsDouble(color["b"])};

        _ambiant = Utils::readSettingAsDouble(setting["power"]);
	}

	Math::Vec3 Ambiant::computeLightContribution(void) const
	{
		return _color * _ambiant;
	}
}
