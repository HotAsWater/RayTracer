#include "Color.hpp"

namespace RayTracer
{
	Color::Color(double r, double g, double b, double a)
	:_r(r), _g(g), _b(b), _a(a) {}

	double Color::getR(void) const
	{
		return _r;
	}
	double Color::getG(void) const
	{
		return _g;
	}
	double Color::getB(void) const
	{
		return _b;
	}
	double Color::getA(void) const
	{
		return _a;
	}

	void Color::setR(double value)
	{
		_r = value;
	}

	void Color::setG(double value)
	{
		_g = value;
	}

	void Color::setB(double value)
	{
		_b = value;
	}

	void Color::setA(double value)
	{
		_a = value;
	}

	Color Color::operator*(const double &value) const
	{
		return (RayTracer::Color) {_r * value, _g * value, _b * value, _a * value};
	}

	Color Color::operator*(const Math::Vec3 &color) const
	{
		return (RayTracer::Color) {_r * color.getX(), _g * color.getY(), _b * color.getZ(), _a};
	}

	Color Color::operator*(const RayTracer::Color &color) const
	{
		return (RayTracer::Color) {_r * color._r, _g * color._g, _b * color._b, _a * color._a};
	}

	Color &Color::operator*=(const Math::Vec3 &color)
	{
		_r *= color.getX();
		_g *= color.getY();
		_b *= color.getZ();
		return *this;
	}

	Color &Color::operator+=(const Math::Vec3 &color)
	{
		_r += color.getX();
		_g += color.getY();
		_b += color.getZ();
		return *this;
	}

	Color &Color::operator+=(const RayTracer::Color &color)
	{
		_r += color._r;
		_g += color._g;
		_b += color._b;
		_a += color._a;
		return *this;
	}

	const Color Color::Black = Color(0.0, 0.0, 0.0, 1.0);
	const Color Color::White = Color(1.0, 1.0, 1.0, 1.0);
	const Color Color::Red   = Color(1.0, 0.0, 0.0, 1.0);
	const Color Color::Green = Color(0.0, 1.0, 0.0, 1.0);
	const Color Color::Blue  = Color(0.0, 0.0, 1.0, 1.0);
}