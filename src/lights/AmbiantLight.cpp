#include "AmbiantLight.hpp"

namespace RayTracer
{
	Ambiant::Ambiant(const Math::Vec3 &color, double ambiant)
	: ALights(color), _ambiant(ambiant) {}

	Ambiant::Ambiant(const libconfig::Setting& setting)
	{
		const auto &color = setting["rgb"];

        _color = (Math::Vec3) {Utils::Util::readSettingAsDouble(color["r"]),
				Utils::Util::readSettingAsDouble(color["g"]),
				Utils::Util::readSettingAsDouble(color["b"])};

        _ambiant = Utils::Util::readSettingAsDouble(setting["power"]);
	}

	Math::Vec3 Ambiant::computeLightContribution(void) const
	{
		return _color * _ambiant;
	}
}

extern "C" std::shared_ptr<RayTracer::ILights> make_ambiant_light(const libconfig::Setting& setting) {
		return std::make_shared<RayTracer::Ambiant> (setting);
}
