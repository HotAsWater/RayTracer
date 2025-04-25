#include "PointLight.hpp"

namespace RayTracer
{
	Point::Point(const Math::Vec3 &color, const Math::Point3D &origin, double constant, double linear, double quadratic)
	: ALights(color), _origin(origin), _constant(constant), _linear(linear), _quadratic(quadratic) {}

	Math::Vec3 Point::computeLightContribution(const RayTracer::HitRecord &hitRecord) const
	{
		Math::Vec3 lightDir = (_origin - hitRecord.getHitPoint()).normalize();
	    double diffuse = std::max((double) {0.0}, hitRecord.getNormal().dot(lightDir));
	    double distance = (_origin - hitRecord.getHitPoint()).getLength();
	    double attenuation = 1.0f / (_constant + _linear * distance + _quadratic * distance * distance);

	    return _color * diffuse * attenuation;
	}
}