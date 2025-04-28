#include "HitRecord.hpp"

namespace RayTracer
{
	HitRecord::HitRecord(): _t(DBL_MAX), _hitObject(nullptr) {}

	Math::Point3D 		HitRecord::getHitPoint(void) const { return _hitPoint; }

	double 				HitRecord::getT(void) const { return _t; }

	RayTracer::Material HitRecord::getMaterial(void) const { return _material; }

	bool                HitRecord::getFrontFace(void) const { return _frontFace; }

	Math::Vec3          HitRecord::getNormal(void) const { return _normal; }

	RayTracer::IPrimitives *HitRecord::getHitObject(void) const { return _hitObject;}

	void 				HitRecord::setHitPoint(const Math::Point3D &point) { _hitPoint = point; }

	void 				HitRecord::setT(double t) { _t = t; }

	void 				HitRecord::setMaterial(const RayTracer::Material &material) { _material = material; }

	void                HitRecord::setHitObject(RayTracer::IPrimitives *prim) { _hitObject = prim; }

	void 				HitRecord::setFaceNormal(const RayTracer::Ray& ray, const Math::Vec3& outward_normal)
	{
		_frontFace = ray.getDirection().dot(outward_normal) < 0;
		_normal = _frontFace ? outward_normal : outward_normal;
	}
}