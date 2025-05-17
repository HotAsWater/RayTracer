#include "BVHPrimitivesBuilder.hpp"
#include <algorithm>    
#include <stdexcept>

namespace RayTracer
{
    BVHNode::BVHNode() : left(nullptr), right(nullptr), object(nullptr) {}

    BVHNode::BVHNode(const std::vector<std::shared_ptr<IPrimitives>> &objects, size_t start, size_t end) {
        auto objs = objects;

        size_t objectSpan = end - start;

        if (objectSpan == 1) {
            object = objs[start];
            box = object->getBBox();  // Assume getBBox() is defined
        } else if (objectSpan == 2) {
            left = std::make_shared<BVHNode>(objs, start, start + 1);
            right = std::make_shared<BVHNode>(objs, start + 1, end);

            box = Math::AABB::mergeBBox(left->box, right->box);
        } else {
            int axis = 1;
            
            auto comparator = [axis](const std::shared_ptr<IPrimitives> &a, const std::shared_ptr<IPrimitives> &b) {
                return a->getBBox().min()[axis] < b->getBBox().min()[axis];
            };

            std::sort(objs.begin() + start, objs.begin() + end, comparator);

            size_t mid = start + objectSpan / 2;
            left = std::make_shared<BVHNode>(objs, start, mid);
            right = std::make_shared<BVHNode>(objs, mid, end);

            box = Math::AABB::mergeBBox(left->box, right->box);
        }
    }

    bool BVHNode::intersect(const Ray &ray, HitRecord &rec) const {
        if (!box.hit(ray, 0.001f, rec.getT())) {
            return false;
        }

        bool hitLeft = left && left->intersect(ray, rec);
        bool hitRight = right && right->intersect(ray, rec);

        if (object) {
            return object->hit(ray, rec);
        }

        return hitLeft || hitRight;
    }

    std::shared_ptr<BVHNode> BVHPrimitivesBuilder::build(const std::vector<std::shared_ptr<IPrimitives>> &objects) {
        return std::make_shared<BVHNode>(objects, 0, objects.size());
    }
}
