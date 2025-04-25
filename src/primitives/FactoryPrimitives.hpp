#pragma once

#include "Sphere.hpp"
#include "Plane.hpp"

namespace RayTracer
{
	class Factory {
	public:
		createPrim(const std::string &primType, std::map<std::string, std::string>) {
			if (primType == type::Sphere) {
			// do craete sphere;
			}
		}
	}
}