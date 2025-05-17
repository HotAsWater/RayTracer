#pragma once

#include <vector>
#include <memory>
#include "../primitives/IPrimitives.hpp"
#include "../math/AABB.hpp"

namespace RayTracer {

    class BVHNode {
    public:
        BVHNode();
        BVHNode(const std::vector<std::shared_ptr<IPrimitives>> &objects, size_t start, size_t end);

        bool intersect(const Ray &ray, HitRecord &rec) const;
    private:
        std::shared_ptr<BVHNode> left;
        std::shared_ptr<BVHNode> right;
        std::shared_ptr<IPrimitives> object;
        Math::AABB box;
    };

    class BVHPrimitivesBuilder {
    public:
        static std::shared_ptr<BVHNode> build(const std::vector<std::shared_ptr<IPrimitives>> &objects);
    };
}
