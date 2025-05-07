#include "ALights.hpp"
#include "../primitives/IPrimitives.hpp"

namespace RayTracer
{
	ALights::ALights(const Math::Vec3 &color)
	: _color(color) {}

	ALights::~ALights() {}

	Math::Vec3 ALights::getColor(void) const { return _color; }

	void ALights::setColor(const Math::Vec3 &color) { _color = color; }

	Math::Vec3 ALights::computeLightContribution(const RayTracer::HitRecord &hitRecord, const std::vector<std::shared_ptr<IPrimitives>>& primitives) const
	{
		double tmp = 0.0;

		for (auto prim : primitives) {
			if (prim)
				tmp = (hitRecord.getT()) * 0;
			break;
		}

		tmp = 0.3;
		return (Math::Vec3) {tmp,tmp,tmp};
	}
		
	Math::Vec3 ALights::computeLightContribution(void) const
	{
		return (Math::Vec3) {0,0,0};
	}

	ALights::LightsError::LightsError(const std::string &message): RayTracer::RayTracerError("LightsError: " + message) {}
}
