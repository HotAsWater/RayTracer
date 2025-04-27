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

	Material::Material(const RayTracer::Color &color, double roughness, double metallic, double specular, double ambient, double shininess)
	:_color(color), _roughness(roughness), _metallic(metallic), _specular(specular), _ambient(ambient), _shininess(shininess) {}

	RayTracer::Color 	Material::getColor() const { return _color; }

	double 		Material::getRoughness() const { return _roughness; }

	double 		Material::getMetallic() const { return _metallic; }

	double 		Material::getSpecular() const { return _specular; }

	double 		Material::getAmbient() const { return _ambient; }

	double 		Material::getShininess() const { return _shininess; }

	void 		Material::setColor(const RayTracer::Color& color) { _color = color; }

	void 		Material::setRoughness(double roughness) { _roughness = roughness; }

	void 		Material::setMetallic(double metallic) { _metallic = metallic; }

	void 		Material::setSpecular(double specular) { _specular = specular; }

	void 		Material::setAmbient(double ambient) { _ambient = ambient; }

	void 		Material::setShininess(double shininess) { _shininess = shininess; }
}
