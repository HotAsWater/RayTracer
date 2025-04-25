#include "AmbiantLight.hpp"

namespace RayTracer
{
	Ambiant::Ambiant(const Math::Vec3 &color, double ambiant)
	: ALights(color), _ambiant(ambiant) {}

	Math::Vec3 Ambiant::computeLightContribution(const RayTracer::HitRecord &hitRecord) const
	{
		return _color * _ambiant + (0 * hitRecord.getT());
	}
}
