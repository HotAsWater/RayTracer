#include "Plane.hpp"

namespace RayTracer
{
	Plane::Plane(const Math::Point3D &origin, const Math::Vec3 &rotation, const RayTracer::Material &material, const Math::Vec3 &direction)
	: APrimitives(origin, rotation, direction, material) {
		_direction.normalize();
	}

	Plane::Plane(const libconfig::Setting& setting)
	{
		const auto &origin = setting["origin"];
		const auto &direction = setting["direction"];
		const auto &rotation = setting["rotation"];
		const auto &material = setting["material"];
		const auto &rgba = material["rgba"];

        _origin = (Math::Point3D) {Utils::Util::readSettingAsDouble(origin["x"]),
					Utils::Util::readSettingAsDouble(origin["y"]),
					Utils::Util::readSettingAsDouble(origin["z"])};

		_direction = (Math::Vec3) {Utils::Util::readSettingAsDouble(direction["x"]),
				Utils::Util::readSettingAsDouble(direction["y"]),
				Utils::Util::readSettingAsDouble(direction["z"])};

		_rotation = (Math::Vec3) {Utils::Util::readSettingAsDouble(rotation["x"]),
					Utils::Util::readSettingAsDouble(rotation["y"]),
					Utils::Util::readSettingAsDouble(rotation["z"])};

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

		_direction = Math::MatrciesMethods::rotateVector(_direction, _rotation).normalize();
	}

	bool Plane::hit(const Ray &ray, RayTracer::HitRecord &hitRecord) const
	{
		double denom = _direction.dot(ray.getDirection());
		double epsilon = 1e-8 * _direction.getLength() * ray.getDirection().getLength();
		if (fabs(denom) > epsilon) {
		    Math::Vec3 p0l0 = _origin - ray.getOrigin();
		    double t = _direction.dot(p0l0) / denom;
		    if (t >= 0 && t < hitRecord.getT()) {
		    	hitRecord.setT(t);
			    hitRecord.setHitPoint(ray.pointForT(t));
			    hitRecord.setMaterial(_material);
			    hitRecord.setFaceNormal(ray, _direction);
			    hitRecord.setHitObject(const_cast <RayTracer::IPrimitives *> (reinterpret_cast<const RayTracer::IPrimitives *> (this)));
		    	return true;
		    }
		}
		return false;
	}

	bool Plane::createBBox() {
	    constexpr float INF = 1e6f;

	    _bbox = Math::AABB (
	        Math::Vec3(-INF, -INF, -INF),
	        Math::Vec3(+INF, +INF, +INF)
	    );
	    return true;
	}
}

extern "C" std::shared_ptr<RayTracer::IPrimitives> make_plane_prim(const libconfig::Setting& setting) {
		return std::make_shared<RayTracer::Plane> (setting);
}
