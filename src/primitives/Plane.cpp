#include "Plane.hpp"

namespace RayTracer
{
	Plane::Plane(const Math::Point3D &origin, const Math::Vec3 &rotation, const RayTracer::Material &material, const Math::Vec3 &normal)
	: APrimitives(origin, rotation, material), _normal(normal.normalize()) {
		_normal = Math::MatrciesMethods::rotateVector(_normal, _rotation);
	}

	Plane::Plane(const libconfig::Setting& setting)
	{
		const auto &origin = setting["origin"];
		const auto &normal = setting["normal"];
		const auto &material = setting["material"];
		const auto &rgba = material["rgba"];

        _origin = (Math::Point3D) {Utils::Util::readSettingAsDouble(origin["x"]),
					Utils::Util::readSettingAsDouble(origin["y"]),
					Utils::Util::readSettingAsDouble(origin["z"])};

		_normal = (Math::Vec3) {Utils::Util::readSettingAsDouble(normal["x"]),
				Utils::Util::readSettingAsDouble(normal["y"]),
				Utils::Util::readSettingAsDouble(normal["z"])};

        RayTracer::Color color = (RayTracer::Color) {Utils::Util::readSettingAsDouble(rgba["r"]),
								Utils::Util::readSettingAsDouble(rgba["g"]),
								Utils::Util::readSettingAsDouble(rgba["b"]),
								Utils::Util::readSettingAsDouble(rgba["a"])};

        _material = (RayTracer::Material) {color,
					Utils::Util::readSettingAsDouble(material["roughness"]),
					Utils::Util::readSettingAsDouble(material["metallic"]),
					Utils::Util::readSettingAsDouble(material["specular"]),
					Utils::Util::readSettingAsDouble(material["ambient"]),
					Utils::Util::readSettingAsDouble(material["shininess"])};

		_normal = Math::MatrciesMethods::rotateVector(_normal, _rotation);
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

extern "C" std::shared_ptr<RayTracer::IPrimitives> make_plane_prim(const libconfig::Setting& setting) {
		return std::make_shared<RayTracer::Plane> (setting);
}
