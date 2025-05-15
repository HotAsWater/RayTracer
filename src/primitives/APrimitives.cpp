#include "APrimitives.hpp"

namespace RayTracer
{
	APrimitives::APrimitives(const Math::Point3D &origin, const Math::Vec3 &rotation, const RayTracer::Material &material)
	:_origin(origin), _rotation(rotation), _material(material) {}

	APrimitives::~APrimitives() {}

	RayTracer::Material APrimitives::getMaterial(void) const { return _material; }

	void APrimitives::setMaterial(const RayTracer::Material &material) { _material = material; }

	Math::Point3D APrimitives::getOrigin(void) const { return _origin; }

	void APrimitives::setOrigin(const Math::Point3D &origin) { _origin = origin; }

	Math::Vec3 APrimitives::getRotation(void) const { return _rotation; }
	
	void APrimitives::setRotation(const Math::Vec3 &rotation) { _rotation = rotation; }

	APrimitives::PrimitivesError::PrimitivesError(const std::string &message): RayTracer::RayTracerError("PrimitivesError: " + message) {}
}
