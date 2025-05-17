#include "AABB.hpp"
#include "../rays/Ray.hpp"

namespace Math {
    AABB::AABB(const Vec3 &a, const Vec3 &b): _min(a), _max(b) {}

    AABB::AABB(const AABB &other): _min(other._min), _max(other._max) {}

    const Vec3 &AABB::min() const { return _min; }
    const Vec3 &AABB::max() const { return _max; }

    bool AABB::hit(const RayTracer::Ray &r, double tMin, double tMax) const {
        for (int a = 0; a < 3; a++) {
            double invD = 1.0f / r.getDirection()[a];
            double t0 = (_min[a] - r.getOrigin()[a]) * invD;
            double t1 = (_max[a] - r.getOrigin()[a]) * invD;
            if (invD < 0.0f) std::swap(t0, t1);
            tMin = t0 > tMin ? t0 : tMin;
            tMax = t1 < tMax ? t1 : tMax;
            if (tMax <= tMin)
                return false;
        }
        return true;
    }

    AABB AABB::mergeBBox(const AABB &box0, const AABB &box1) {
        Vec3 small(
            std::min(box0.min().getX(), box1.min().getX()),
            std::min(box0.min().getY(), box1.min().getY()),
            std::min(box0.min().getZ(), box1.min().getZ())
        );
        Vec3 big(
            std::max(box0.max().getX(), box1.max().getX()),
            std::max(box0.max().getY(), box1.max().getY()),
            std::max(box0.max().getZ(), box1.max().getZ())
        );
        return AABB(small, big);
    }

    AABB &AABB::operator=(const AABB &other)
    {
        if (this != &other) {
            _min = other._min;
            _max = other._max;
        }
        return *this;
    }
}
