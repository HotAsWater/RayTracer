#pragma once

#include "../material/Material.hpp"
#include "Ray.hpp"

#include <climits>
#include <cfloat>

namespace RayTracer
{
    class IPrimitives;

    class HitRecord {
    private:
        Math::Point3D _hitPoint;
        double _t;
        RayTracer::Material _material;        
        Math::Vec3 _normal;

        RayTracer::IPrimitives *_hitObject;
        bool _frontFace;
        // Vector2 uv; can be used for texture mapping here

    public:
        HitRecord();

        Math::Point3D       getHitPoint(void) const;
        double              getT(void) const;
        RayTracer::Material getMaterial(void) const;
        bool                getFrontFace(void) const;
        Math::Vec3          getNormal(void) const;
        RayTracer::IPrimitives *getHitObject(void) const;

        void                setHitPoint(const Math::Point3D &point);
        void                setT(double t);
        void                setMaterial(const RayTracer::Material &material);
        void                setHitObject(RayTracer::IPrimitives *prim);
        void                setFaceNormal(const RayTracer::Ray& ray, const Math::Vec3& outward_normal);
    protected:
    };
}
