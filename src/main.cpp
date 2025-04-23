#include "primitives/Sphere.hpp"
#include "primitives/Plane.hpp"
#include "vision/Camera.hpp"

#include <cstdio>

#define WIDTH 1920.0
#define HEIGHT 1080.0

int main ()
{
	std::vector<sf::Color> lignes;
	std::vector<std::vector<sf::Color>> colones;

	RayTracer::Sphere sphere1(Math::Point3D(40, 60, 5), RayTracer::Material(sf::Color::Red), 25.0);
	// RayTracer::Sphere sphere2(Math::Point3D(-10, -40, 20), RayTracer::Material(sf::Color::Blue), 25.0);
	RayTracer::Plane plane(Math::Point3D(0, 0, 0), RayTracer::Material(sf::Color::Green), Math::Vec3(0, 1, 0));
	
	Math::Point3D camera_origin(0, 10, -100);

	double aspect_ratio = WIDTH / HEIGHT;
    double fov = 72.0;
	RayTracer::Camera cam(camera_origin, fov, aspect_ratio);

	for (double y = 0; y < HEIGHT; ++y)
	{
		for (double x = 0; x < WIDTH; ++x)
		{
			double u = x / WIDTH;
			double v = y / HEIGHT;
			RayTracer::Ray r = cam.ray(u, v);
			if (sphere1.hit(r)) {
				lignes.push_back(sphere1.getMaterial().getColor());
			// } else if (sphere2.hit(r)) {
				// lignes.push_back(sphere2.getMaterial().getColor());
			} else if (plane.hit(r)) {
				lignes.push_back(plane.getMaterial().getColor());
			} else {
				lignes.push_back(sf::Color::Black);
			}
		}
		colones.insert(colones.begin(), lignes);
		lignes.clear();
	}

	// RayTracer::Ray r = cam.ray(0.5, 0.5);

	// printf("o = %.2f %.2f %.2f dir = %.2f %.2f %.2f\n", r.getOrigin().getX(), r.getOrigin().getY(), r.getOrigin().getZ(), r.getDirection().getX(), r.getDirection().getY(), r.getDirection().getZ());

	printf("P3\n");
	printf("%d %d\n", 1920, 1080);
	printf("255\n\n");
	for (auto colone : colones) {
		for (auto chr : colone) {
			if (chr == sf::Color::Black) {
				printf("0 0 0\n");
			} else if (chr == sf::Color::Red) {
				printf("255 0 0\n");
			} else if (chr == sf::Color::Green) {
				printf("0 255 0\n");
			} else if (chr == sf::Color::Blue) {
				printf("0 0 255\n");
			} else if (chr == sf::Color::White) {
				printf("0 0 0\n");
			} else {
				printf("0 0 0\n");
			}
		}
		printf("\n");
	}
}