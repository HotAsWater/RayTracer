#include "Simulation.hpp"

#include <cstdio>


int main(int argc, char **argv)
{
	if (argc == 2 || argc == 3) {
		bool live = false;
		if (argc == 3 && std::string(argv[2]) == "--live") { live = true; }
		RayTracer::Simulation sim((std::string) {argv[1]}, live);
		try {
			sim.startSimulation();
		} catch (const RayTracer::RayTracerError& e) {
			std::cerr << "Caught ray tracing error: " << e.what() << std::endl;
			return 84;
		}
	}
}