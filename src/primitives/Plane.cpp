#include "Plane.hpp"

namespace RayTracer
{
	Plane::Plane(const Math::Point3D &origin, const RayTracer::Material &material, const Math::Vec3 &normal)
	: APrimitives(origin, material), _normal(normal.normalize()) {}

	Plane::Plane(const libconfig::Setting& setting)
	{
		const auto &origin = setting["origin"];
		const auto &normal = setting["normal"];
		const auto &material = setting["material"];
		const auto &rgba = material["rgba"];

        _origin = (Math::Point3D) {Utils::readSettingAsDouble(origin["x"]),
					Utils::readSettingAsDouble(origin["y"]),
					Utils::readSettingAsDouble(origin["z"])};

		_normal = (Math::Vec3) {Utils::readSettingAsDouble(normal["x"]),
				Utils::readSettingAsDouble(normal["y"]),
				Utils::readSettingAsDouble(normal["z"])};

        RayTracer::Color color = (RayTracer::Color) {Utils::readSettingAsDouble(rgba["r"]),
								Utils::readSettingAsDouble(rgba["g"]),
								Utils::readSettingAsDouble(rgba["b"]),
								Utils::readSettingAsDouble(rgba["a"])};

        _material = (RayTracer::Material) {color,
					Utils::readSettingAsDouble(material["roughness"]),
					Utils::readSettingAsDouble(material["metallic"]),
					Utils::readSettingAsDouble(material["specular"]),
					Utils::readSettingAsDouble(material["ambient"]),
					Utils::readSettingAsDouble(material["shininess"])};

	}

	bool Plane::hit(const Ray &ray, RayTracer::HitRecord &hitRecord) const
	{
		float denom = _normal.dot(ray.getDirection());
		if (fabs(denom) > 1e-6f) {
		    Math::Vec3 p0l0 = _origin - ray.getOrigin();
		    float t = _normal.dot(p0l0) / denom;
		    if (t >= 0) {
		    	hitRecord.setT(t);
			    hitRecord.setHitPoint(ray.pointForT(t));
			    hitRecord.setMaterial(_material);
			    hitRecord.setFaceNormal(ray, _normal.normalize());
			    hitRecord.setHitObject(const_cast <RayTracer::IPrimitives *> (reinterpret_cast<const RayTracer::IPrimitives *> (this)));
		    	return true;
		    }
		}
		return false;
	}
}