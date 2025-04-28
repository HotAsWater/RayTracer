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

        _color = (Math::Vec3) {Utils::readSettingAsDouble(color["r"]),
				Utils::readSettingAsDouble(color["g"]),
				Utils::readSettingAsDouble(color["b"])};

        _direction = (Math::Vec3) {Utils::readSettingAsDouble(direction["x"]),
					Utils::readSettingAsDouble(direction["y"]),
					Utils::readSettingAsDouble(direction["z"])};
	}

	Math::Vec3 Directional::computeLightContribution(const RayTracer::HitRecord &hitRecord, const std::vector<std::shared_ptr<IPrimitives>> &primitives) const
	{
		RayTracer::Ray shadowRay(hitRecord.getHitPoint(), _direction.getReverse());
						
		for (auto prim : primitives) {
			if (prim.get() == hitRecord.getHitObject()) { continue; }
			RayTracer::HitRecord primHit;
			if (prim->hit(shadowRay, primHit)) {
				return (Math::Vec3) {0,0,0};
			}
		}

		Math::Vec3 lightDir = _direction.getReverse().normalize();

	    double diffuse = std::max((double) {0.0}, hitRecord.getNormal().dot(lightDir));

	    return _color * diffuse;
	}
}