#pragma once

#include "Vector3D.hpp"

namespace RayTracer
{
    class Ray;

    class IPrimitives;
}

namespace Math {
    class AABB {
    public:
        AABB() = default;
        AABB(const Vec3 &a, const Vec3 &b);
        AABB(const AABB &other);

        const Vec3 &min() const;
        const Vec3 &max() const;

        bool hit(const RayTracer::Ray &r, double tMin, double tMax) const;

        static AABB mergeBBox(const AABB &box0, const AABB &box1);

        AABB &operator=(const AABB &other);
    private:
        Vec3 _min, _max;
    };
}
