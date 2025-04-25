#include "Material.hpp"

namespace RayTracer
{
	Material::Material(const RayTracer::Color &color)
	{
		_color = color;
		_roughness = 1.0;
		_metallic = 0.0;
		_specular = 0.0;
		_ambient = 0.0;
		_shininess = 0.0;
	}

	Material::Material(const RayTracer::Color &color, float roughness, float metallic, float specular, float ambient, float shininess)
	:_color(color), _roughness(roughness), _metallic(metallic), _specular(specular), _ambient(ambient), _shininess(shininess) {}

	RayTracer::Color 	Material::getColor() const
	{
		return _color;
	}

	float 		Material::getRoughness() const
	{
		return _roughness;
	}

	float 		Material::getMetallic() const
	{
		return _metallic;
	}

	float 		Material::getSpecular() const
	{
		return _specular;
	}

	float 		Material::getAmbient() const
	{
		return _ambient;
	}

	float 		Material::getShininess() const
	{
		return _shininess;
	}

	void 		Material::setColor(const RayTracer::Color& color)
	{
		_color = color;
	}

	void 		Material::setRoughness(float roughness)
	{
		_roughness = roughness;
	}

	void 		Material::setMetallic(float metallic)
	{
		_metallic = metallic;
	}

	void 		Material::setSpecular(float specular)
	{
		_specular = specular;
	}

	void 		Material::setAmbient(float ambient)
	{
		_ambient = ambient;
	}

	void 		Material::setShininess(float shininess)
	{
		_shininess = shininess;
	}
}
