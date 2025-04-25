#include "DirectionalLight.hpp"

namespace RayTracer
{
	Directional::Directional(const Math::Vec3 &color, const Math::Vec3 &direction)
	: ALights(color), _direction(direction) {}

	Math::Vec3 Directional::computeLightContribution(const RayTracer::HitRecord &hitRecord) const
	{
		Math::Vec3 lightDir = _direction.normalize();
	    
	    double diffuse = std::max((double) {0.0}, hitRecord.getNormal().dot(lightDir));

	    return _color * diffuse;
	}
}