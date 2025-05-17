#pragma once

#include "IPrimitives.hpp"

namespace RayTracer
{
	class APrimitives : public IPrimitives {
	private:
	public:
		class PrimitivesError : public RayTracer::RayTracerError {
		public:
			explicit PrimitivesError(const std::string& message);
		};

		APrimitives() = default;
		APrimitives(const Math::Point3D &origin, const Math::Vec3 &rotation, const Math::Vec3 &direction, const RayTracer::Material &material);
		~APrimitives();

		RayTracer::Material getMaterial(void) const;
		void setMaterial(const RayTracer::Material &material);

		Math::Point3D getOrigin(void) const;
		void setOrigin(const Math::Point3D &origin);

		Math::Vec3 getRotation(void) const;
		void setRotation(const Math::Vec3 &rotation);

		Math::Vec3 getDirection(void) const;
		void setDirection(const Math::Vec3 &direction);

		Math::AABB getBBox() const;
		void setBBox(const Math::AABB &newbb);
	protected:
		Math::Point3D _origin;
		Math::Vec3 _rotation;
		Math::Vec3 _direction;
		RayTracer::Material _material;
		Math::AABB _bbox;
	};
}
