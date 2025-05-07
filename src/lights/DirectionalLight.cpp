#include "DirectionalLight.hpp"
#include "../primitives/IPrimitives.hpp"

namespace RayTracer
{
	Directional::Directional(const Math::Vec3 &color, const Math::Vec3 &direction)
	: ALights(color), _direction(direction) {}

	Directional::Directional(const libconfig::Setting& setting)
	{
		const auto &color = setting["rgb"];
		const auto &direction = setting["direction"];

        _color = (Math::Vec3) {Utils::Util::readSettingAsDouble(color["r"]),
				Utils::Util::readSettingAsDouble(color["g"]),
				Utils::Util::readSettingAsDouble(color["b"])};

        _direction = (Math::Vec3) {Utils::Util::readSettingAsDouble(direction["x"]),
					Utils::Util::readSettingAsDouble(direction["y"]),
					Utils::Util::readSettingAsDouble(direction["z"])};
	}

	Math::Vec3 Directional::computeLightContribution(const RayTracer::HitRecord &hitRecord, const std::vector<std::shared_ptr<IPrimitives>> &primitives) const
	{
		RayTracer::Ray shadowRay(hitRecord.getHitPoint(), _direction.getReverse());
				
		RayTracer::HitRecord primHit;		
		for (const auto &prim : primitives) {
			if (prim.get() == hitRecord.getHitObject()) { continue; }
			if (prim->hit(shadowRay, primHit) && primHit.getT() > 0.00001) {
				return (Math::Vec3) {0,0,0};
			}
		}

		Math::Vec3 lightDir = _direction.getReverse().normalize();

	    double diffuse = std::max((double) {0.0}, hitRecord.getNormal().dot(lightDir));

	    return _color * diffuse;
	}
}

extern "C" std::shared_ptr<RayTracer::ILights> make_directional_light(const libconfig::Setting& setting) {
		return std::make_shared<RayTracer::Directional> (setting);
}
