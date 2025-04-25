#include "primitives/Sphere.hpp"
#include "primitives/Plane.hpp"
#include "Scene.hpp"
#include "Simulation.hpp"

#include <cstdio>


int main(int argc, char **argv)
{
	if (argc == 2) {
		RayTracer::Simulation sim((std::string) {argv[1]});
		sim.startSimulation();
	}
}