#include "APrimitives.hpp"

namespace RayTracer
{
	APrimitives::APrimitives(const Math::Point3D &origin, const RayTracer::Material &material)
	:_origin(origin), _material(material) {}

	APrimitives::~APrimitives() {}

	RayTracer::Material APrimitives::getMaterial(void) const { return _material; }

	void APrimitives::setMaterial(const RayTracer::Material &material) { _material = material; }

	Math::Point3D APrimitives::getOrigin(void) const { return _origin; }

	void APrimitives::setOrigin(const Math::Point3D &origin) { _origin = origin; }

	APrimitives::PrimitivesError::PrimitivesError(const std::string &message): RayTracer::RayTracerError("PrimitivesError: " + message) {}
}
