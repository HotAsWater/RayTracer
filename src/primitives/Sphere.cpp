#include "Sphere.hpp"

namespace RayTracer
{
	Sphere::Sphere(const Math::Point3D &origin, const Math::Vec3 &direction, const Math::Vec3 &rotation, const RayTracer::Material &material, double radius)
	: APrimitives(origin, rotation, direction, material), _radius(radius)
	{
		if (radius <= 0.0f) {
    		throw APrimitives::PrimitivesError("Sphere radius must be positive");
		}
	}

	Sphere::Sphere(const libconfig::Setting& setting)
	{
		const auto &origin = setting["origin"];
		const auto &direction = setting["direction"];
		const auto &material = setting["material"];
		const auto &rotation = setting["rotation"];
		const auto &rgba = material["rgba"];

        _radius = Utils::Util::readSettingAsDouble(setting["r"]);

        if (_radius <= 0.0f) {
    		throw APrimitives::PrimitivesError("Sphere radius must be positive");
		}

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

	bool Sphere::hit(const Ray &ray, RayTracer::HitRecord &hitRecord) const {
        Math::Vec3 oc = ray.getOrigin() - _origin;
        double a = ray.getDirection().dot(ray.getDirection());
        double b = oc.dot(ray.getDirection()) * 2;
        double c = oc.dot(oc) - _radius * _radius;

        double discriminant = b * b - a * c * 4;
        if (discriminant > 0) {
		    double t1 = (-b - std::sqrt(discriminant)) / (2 * a);
		    // double t2 = (-b + std::sqrt(discriminant)) / (2 * a);

		    if (t1 < hitRecord.getT()) {
			    hitRecord.setT(t1);
			    hitRecord.setHitPoint(ray.pointForT(t1));
			    hitRecord.setMaterial(_material);
			    hitRecord.setFaceNormal(ray, (hitRecord.getHitPoint() - _origin).normalize());
			    hitRecord.setHitObject(const_cast <RayTracer::IPrimitives *> (reinterpret_cast<const RayTracer::IPrimitives *> (this)));
			}
		   	return true;
		}
		return false;
    }

    bool Sphere::createBBox(void) {
	    _bbox = Math::AABB (
	        _origin - Math::Vec3(_radius, _radius, _radius),
	        _origin + Math::Vec3(_radius, _radius, _radius)
	    );
	    return true;
	}
}

extern "C" std::shared_ptr<RayTracer::IPrimitives> make_sphere_prim(const libconfig::Setting& setting) {
		return std::make_shared<RayTracer::Sphere> (setting);
}
