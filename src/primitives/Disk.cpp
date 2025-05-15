#include "Disk.hpp"

namespace RayTracer
{
	Disk::Disk(const Math::Point3D &origin, const Math::Vec3 &rotation, const RayTracer::Material &material, double radius, const Math::Vec3 &direction)
	: APrimitives(origin, rotation, direction, material), _radius(radius)
	{
		if (radius <= 0.0f) {
    		throw std::invalid_argument("Disk radius must be positive");
		}
	}

	Disk::Disk(const libconfig::Setting& setting)
	{
		const auto &origin = setting["origin"];
		const auto &direction = setting["direction"];
		const auto &rotation = setting["rotation"];
		const auto &material = setting["material"];
		const auto &rgba = material["rgba"];

		_radius = Utils::Util::readSettingAsDouble(setting["r"]);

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

		_direction = Math::MatrciesMethods::rotateVector(_direction, _rotation);
	}

	bool Disk::hit(const Ray &ray, RayTracer::HitRecord &hitRecord) const {
	    float denom = _direction.dot(ray.getDirection());
		if (fabs(denom) > 1e-6f) {
		    Math::Vec3 p0l0 = _origin - ray.getOrigin();
		    float t = _direction.dot(p0l0) / denom;
		    if (t >= 0) {
		    	Math::Point3D hitPoint = ray.pointForT(t);
		    	double lenghtHtoO = (hitPoint - _origin).getLength();
		    	if (lenghtHtoO < _radius) {
		    		hitRecord.setT(t);
				    hitRecord.setHitPoint(hitPoint);
				    hitRecord.setMaterial(_material);
				    hitRecord.setFaceNormal(ray, _direction.normalize());
				    hitRecord.setHitObject(const_cast <RayTracer::IPrimitives *> (reinterpret_cast<const RayTracer::IPrimitives *> (this)));
			    	return true;
		    	}
		    }
		}
		return false;
	}
}

extern "C" std::shared_ptr<RayTracer::IPrimitives> make_disk_prim(const libconfig::Setting& setting) {
		return std::make_shared<RayTracer::Disk> (setting);
}
