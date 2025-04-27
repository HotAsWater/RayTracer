#pragma once

#include "Color.hpp"

namespace RayTracer
{
	class Material {
	private:
		RayTracer::Color _color;
		double _roughness;
	    double _metallic;
	    double _specular;
	    double _ambient;
	    double _shininess;
	public:
		Material(const RayTracer::Color &color = RayTracer::Color::Black);
		Material(const RayTracer::Color &color, double roughness, double metallic, double specular, double ambient, double shininess);

		RayTracer::Color getColor() const;
		double getRoughness() const;
		double getMetallic() const;
		double getSpecular() const;
		double getAmbient() const;
		double getShininess() const;

		void setColor(const RayTracer::Color& color);
		void setRoughness(double roughness);
		void setMetallic(double metallic);
		void setSpecular(double specular);
		void setAmbient(double ambient);
		void setShininess(double shininess);
	protected:
	};
}