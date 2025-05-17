#include "APrimitives.hpp"

namespace RayTracer
{
	APrimitives::APrimitives(const Math::Point3D &origin, const Math::Vec3 &rotation, const Math::Vec3 &direction, const RayTracer::Material &material)
	:_origin(origin), _rotation(rotation), _direction(direction), _material(material) {
		_direction = Math::MatrciesMethods::rotateVector(_direction, _rotation);
	}

	APrimitives::~APrimitives() {}

	RayTracer::Material APrimitives::getMaterial(void) const { return _material; }

	void APrimitives::setMaterial(const RayTracer::Material &material) { _material = material; }

	Math::Point3D APrimitives::getOrigin(void) const { return _origin; }

	void APrimitives::setOrigin(const Math::Point3D &origin) { _origin = origin; }

	Math::Vec3 APrimitives::getRotation(void) const { return _rotation; }
	
	void APrimitives::setRotation(const Math::Vec3 &rotation) { _rotation = rotation; }

	Math::Vec3 APrimitives::getDirection(void) const { return _direction; }
	
	void APrimitives::setDirection(const Math::Vec3 &direction) { _direction = direction; }

	Math::AABB APrimitives::getBBox() const { return _bbox; }
	
	void APrimitives::setBBox(const Math::AABB &newbb) { _bbox = newbb; }

	APrimitives::PrimitivesError::PrimitivesError(const std::string &message): RayTracer::RayTracerError("PrimitivesError: " + message) {}
}
