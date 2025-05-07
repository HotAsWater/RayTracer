#pragma once

#include "ILights.hpp"

namespace RayTracer
{
	class ALights : public ILights{
	private:
	public:
		class LightsError : public RayTracer::RayTracerError {
		public:
			explicit LightsError(const std::string& message);
		};
		ALights() = default;
		ALights(const Math::Vec3 &color);
		~ALights();

		Math::Vec3 getColor(void) const;

		void setColor(const Math::Vec3 &color);

		virtual Math::Vec3 computeLightContribution(const RayTracer::HitRecord &hitRecord, const std::vector<std::shared_ptr<IPrimitives>>& primitives) const override;
		
		virtual Math::Vec3 computeLightContribution(void) const override;
	protected:
		Math::Vec3 _color;
	};
}
