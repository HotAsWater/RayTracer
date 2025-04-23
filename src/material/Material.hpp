#pragma once

#include <SFML/Graphics/Color.hpp>

namespace RayTracer
{
	class Material {
	private:
		sf::Color _color;
		float _roughness;
	    float _metallic;
	    float _specular;
	    float _ambient;
	    float _shininess;
	public:
		Material(const sf::Color &color);
		Material(const sf::Color &color, float roughness, float metallic, float specular, float ambient, float shininess);

		sf::Color getColor() const;
		float getRoughness() const;
		float getMetallic() const;
		float getSpecular() const;
		float getAmbient() const;
		float getShininess() const;

		void setColor(const sf::Color& color);
		void setRoughness(float roughness);
		void setMetallic(float metallic);
		void setSpecular(float specular);
		void setAmbient(float ambient);
		void setShininess(float shininess);
	protected:
	};
}