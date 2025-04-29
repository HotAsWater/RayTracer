#include "Cylinder.hpp"

namespace RayTracer
{
	Cylinder::Cylinder(const Math::Point3D &origin, const RayTracer::Material &material, double radius, Math::Vec3 direction, double maxT, bool isInfinite)
	: APrimitives(origin, material), _radius(radius), _direction(direction), _maxT(maxT), _isInfinite(isInfinite)
	{
		if (radius <= 0.0f) {
    		throw std::invalid_argument("Cylinder radius must be positive");
		}

		_originDisk = (RayTracer::Disk) {_origin, _material, _radius, -_direction.normalize()};
		
		_endDisk = (RayTracer::Disk) {_origin + (_direction * _maxT), _material, _radius, _direction.normalize()};
	}

	Cylinder::Cylinder(const libconfig::Setting& setting)
	{
		const auto &origin = setting["origin"];
		const auto &direction = setting["direction"];
		const auto &material = setting["material"];
		const auto &rgba = material["rgba"];

        if (!setting.exists("t")) {
        	_isInfinite = true;
        } else {
        	_maxT = Utils::readSettingAsDouble(setting["t"]);
        	_isInfinite = false;
        }

        _radius = Utils::readSettingAsDouble(setting["r"]);

        _origin = (Math::Point3D) {Utils::readSettingAsDouble(origin["x"]),
					Utils::readSettingAsDouble(origin["y"]),
					Utils::readSettingAsDouble(origin["z"])};

		_direction = (Math::Vec3) {Utils::readSettingAsDouble(direction["x"]),
					Utils::readSettingAsDouble(direction["y"]),
					Utils::readSettingAsDouble(direction["z"])};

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

		_originDisk = (RayTracer::Disk) {_origin, _material, _radius, -_direction.normalize()};
		
		_endDisk = (RayTracer::Disk) {_origin + (_direction * _maxT), _material, _radius, _direction.normalize()};
	}

	bool Cylinder::hit(const Ray &ray, RayTracer::HitRecord &hitRecord) const {
	    const Math::Point3D& X = ray.getOrigin();
	    const Math::Vec3& D = ray.getDirection();

	    Math::Vec3 V = _direction.normalize();

	    Math::Vec3 deltaP = X - _origin;

	    double D_dot_V = D.dot(V);
	    double deltaP_dot_V = deltaP.dot(V);

	    double a = D.dot(D) - D_dot_V * D_dot_V;
	    double b_half = D.dot(deltaP) - D_dot_V * deltaP_dot_V;
	    double c = deltaP.dot(deltaP) - deltaP_dot_V * deltaP_dot_V - _radius * _radius;

	    double discriminant = b_half * b_half - a * c;

	    if (discriminant < 0.0)
	        return false;

	    double sqrtDiscriminant = std::sqrt(discriminant);

	    double t1 = (-b_half - sqrtDiscriminant) / a;
	    double t2 = (-b_half + sqrtDiscriminant) / a;

	    double t = (t1 > 0) ? t1 : ((t2 > 0) ? t2 : -1);

	    if (t < 0)
	        return false;

	    double m = D_dot_V * t + deltaP_dot_V;

	    if (!_isInfinite) {
	        if (m < 0 || m > _maxT) {
	        	if (_originDisk.hit(ray, hitRecord) || _endDisk.hit(ray, hitRecord)) {
	        		return true;
	        	}
	            return false;
	        }
	    }

	    Math::Point3D hitPoint = ray.pointForT(t);

	    Math::Point3D axisPoint = _origin + V * m;
	    Math::Vec3 normal = (hitPoint - axisPoint).normalize();

	    hitRecord.setT(t);
	    hitRecord.setHitPoint(hitPoint);
	    hitRecord.setMaterial(_material);
	    hitRecord.setFaceNormal(ray, normal);
	    hitRecord.setHitObject(const_cast<RayTracer::IPrimitives *>(reinterpret_cast<const RayTracer::IPrimitives *>(this)));
	    return true;
	}

}