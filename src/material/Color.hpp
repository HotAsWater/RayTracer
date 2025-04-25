#pragma once

#include "../math/Vector3D.hpp"

namespace RayTracer
{
	class Color {
	private:
		double _r;
		double _g;
		double _b;
		double _a;
	public:
		Color(double r = 0.0f, double g = 0.0f, double b = 0.0f, double a = 1.0f);

		double getR(void) const;
		double getG(void) const;
		double getB(void) const;
		double getA(void) const;

		void setR(double value);
		void setG(double value);
		void setB(double value);
		void setA(double value);

		Color operator*(const double &value) const;
		Color operator*(const Math::Vec3 &color) const;
		Color operator*(const RayTracer::Color &color) const;
		
		Color &operator*=(const Math::Vec3 &color);
		Color &operator+=(const Math::Vec3 &color);
		Color &operator+=(const RayTracer::Color &color);

		static const Color Black;
		static const Color White;
		static const Color Red;
		static const Color Green;
		static const Color Blue;
	protected:
	};
}