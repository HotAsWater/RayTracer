#pragma once

#include "../math/MathInclude.hpp"
#include "../material/Material.hpp"
#include "../rays/Ray.hpp"
#include "../rays/HitRecord.hpp"
#include "../utils/Utils.hpp"
#include "../error/Error.hpp"

#include <libconfig.h++>

namespace RayTracer
{
	class IPrimitives {
	public:
		virtual ~IPrimitives() = default;

		virtual bool hit(const Ray &ray, RayTracer::HitRecord &hitRecord) const = 0;

    	virtual RayTracer::Material getMaterial(void) const = 0;
		virtual void setMaterial(const RayTracer::Material &material) = 0;

		virtual Math::Point3D getOrigin(void) const = 0;
		virtual void setOrigin(const Math::Point3D &origin) = 0;

		virtual Math::Vec3 getRotation(void) const = 0;
		virtual void setRotation(const Math::Vec3 &origin) = 0;

		virtual Math::Vec3 getDirection(void) const = 0;
		virtual void setDirection(const Math::Vec3 &direction) = 0;

		virtual Math::AABB getBBox() const = 0;
		virtual void setBBox(const Math::AABB &newbb) = 0;

		virtual bool createBBox(void) = 0;
	};
}
