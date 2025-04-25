#include "ALights.hpp"

namespace RayTracer
{
	ALights::ALights(const Math::Vec3 &color)
	: _color(color) {}

	ALights::~ALights() {}

	Math::Vec3 ALights::getColor(void) const
	{
		return _color;
	}

	void ALights::setColor(const Math::Vec3 &color)
	{
		_color = color;
	}
}