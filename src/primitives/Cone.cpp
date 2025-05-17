#include "Cone.hpp"

namespace RayTracer
{
	Cone::Cone(const Math::Point3D &origin, const Math::Vec3 &rotation, const RayTracer::Material &material, double radius, Math::Vec3 direction, double maxT, bool isInfinite)
	: APrimitives(origin, rotation, direction, material), _radius(radius), _maxT(maxT), _isInfinite(isInfinite)
	{
		if (radius <= 0.0f) {
    		throw std::invalid_argument("Cone radius must be positive");
		}
		
		_originDisk = (RayTracer::Disk) {_origin + (_direction * _maxT), (Math::Vec3) {}, _material, _radius, _direction.normalize()};
	}

	Cone::Cone(const libconfig::Setting& setting)
	{
		const auto &origin = setting["origin"];
		const auto &rotation = setting["rotation"];
		const auto &direction = setting["direction"];
		const auto &material = setting["material"];
		const auto &rgba = material["rgba"];
        
        _maxT = Utils::Util::readSettingAsDouble(setting["t"]);

        _radius = Utils::Util::readSettingAsDouble(setting["r"]);

        _rotation = (Math::Vec3) {Utils::Util::readSettingAsDouble(rotation["x"]),
					Utils::Util::readSettingAsDouble(rotation["y"]),
					Utils::Util::readSettingAsDouble(rotation["z"])};

        _origin = (Math::Point3D) {Utils::Util::readSettingAsDouble(origin["x"]),
					Utils::Util::readSettingAsDouble(origin["y"]),
					Utils::Util::readSettingAsDouble(origin["z"])};

		_direction = (Math::Vec3) {Utils::Util::readSettingAsDouble(direction["x"]),
					Utils::Util::readSettingAsDouble(direction["y"]),
					Utils::Util::readSettingAsDouble(direction["z"])};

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

		if (!setting.exists("inf")) {
        	_isInfinite = false;
        	_originDisk = (RayTracer::Disk) {_origin + (_direction * _maxT), (Math::Vec3) {}, _material, _radius, _direction.normalize()};
        } else {
        	_isInfinite = true;
        }
	}

	bool Cone::hit(const Ray &ray, RayTracer::HitRecord &hitRecord) const {
	    const Math::Point3D& X = ray.getOrigin();
	    const Math::Vec3& D = ray.getDirection();

	    Math::Vec3 V = _direction.normalize(); // Cone axis
	    Math::Vec3 deltaP = X - _origin;

	    double D_dot_V = D.dot(V);
	    double deltaP_dot_V = deltaP.dot(V);

	    double tanTheta = _radius / _maxT;
	    double tanTheta2 = tanTheta * tanTheta;

	    // Quadratic coefficients for cone
	    double a = D.dot(D) - (1 + tanTheta2) * D_dot_V * D_dot_V;
	    double b_half = D.dot(deltaP) - (1 + tanTheta2) * D_dot_V * deltaP_dot_V;
	    double c = deltaP.dot(deltaP) - (1 + tanTheta2) * deltaP_dot_V * deltaP_dot_V;

	    double discriminant = b_half * b_half - a * c;

	    if (discriminant < 0.0)
	        return false;

	    double sqrtDiscriminant = std::sqrt(discriminant);
	    double t1 = (-b_half - sqrtDiscriminant) / a;
	    double t2 = (-b_half + sqrtDiscriminant) / a;

	    double t = (t1 > 0) ? t1 : ((t2 > 0) ? t2 : -1);
	    if (t < 0)
	        return false;

	    // Compute height (m = projection on axis)
	    double m = D_dot_V * t + deltaP_dot_V;

	    // Check if point is within cone height
	    if (!_isInfinite) {
	        if (m < 0 || m > _maxT) {
	            // Try hitting the base disk
	            if (_originDisk.hit(ray, hitRecord)) {
	                return true;
	            }
	            return false;
	        }
	    }

	    // Valid cone side hit
	    Math::Point3D hitPoint = ray.pointForT(t);
	    Math::Point3D axisPoint = _origin + V * m;

	    // Compute normal using cone surface derivative
	    Math::Vec3 radial = (hitPoint - axisPoint).normalize();
	    // Math::Vec3 slant = (_radius / _maxT) * V; // Slant height vector
	    Math::Vec3 normal = (radial * _maxT - V * _radius).normalize();

	    if (t < hitRecord.getT()) {
		    hitRecord.setT(t);
		    hitRecord.setHitPoint(hitPoint);
		    hitRecord.setMaterial(_material);
		    hitRecord.setFaceNormal(ray, normal);
		    hitRecord.setHitObject(const_cast<RayTracer::IPrimitives *>(reinterpret_cast<const RayTracer::IPrimitives *>(this)));
		}
	    return true;
	}

	bool Cone::createBBox() {
	    constexpr float INF = 1e6f;

	    _bbox = Math::AABB(
	        Math::Vec3(-INF, -INF, -INF),
	        Math::Vec3(+INF, +INF, +INF)
	    );
	    return true;
	}
}

extern "C" std::shared_ptr<RayTracer::IPrimitives> make_cone_prim(const libconfig::Setting& setting) {
		return std::make_shared<RayTracer::Cone> (setting);
}
