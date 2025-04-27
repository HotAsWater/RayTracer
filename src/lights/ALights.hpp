#pragma once

#include "ILights.hpp"

namespace RayTracer
{
	class ALights : public ILights{
	private:
	public:
		ALights() = default;
		ALights(const Math::Vec3 &color);
		~ALights();

		Math::Vec3 getColor(void) const;

		void setColor(const Math::Vec3 &color);
	protected:
		Math::Vec3 _color;
	};
}