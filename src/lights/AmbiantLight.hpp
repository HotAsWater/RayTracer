#pragma once

#include "ALights.hpp"

namespace RayTracer
{
	class Ambiant : public ALights {
	private:
		double _ambiant;
	public:
		Ambiant(const Math::Vec3 &color, double ambiant);

		Math::Vec3 computeLightContribution(const RayTracer::HitRecord &hitRecord) const override;
	protected:
	};
}
