#pragma once

#include "Color.hpp"

namespace RayTracer
{
	class Material {
	private:
		RayTracer::Color _color;
		float _roughness;
	    float _metallic;
	    float _specular;
	    float _ambient;
	    float _shininess;
	public:
		Material(const RayTracer::Color &color = RayTracer::Color::Black);
		Material(const RayTracer::Color &color, float roughness, float metallic, float specular, float ambient, float shininess);

		RayTracer::Color getColor() const;
		float getRoughness() const;
		float getMetallic() const;
		float getSpecular() const;
		float getAmbient() const;
		float getShininess() const;

		void setColor(const RayTracer::Color& color);
		void setRoughness(float roughness);
		void setMetallic(float metallic);
		void setSpecular(float specular);
		void setAmbient(float ambient);
		void setShininess(float shininess);
	protected:
	};
}