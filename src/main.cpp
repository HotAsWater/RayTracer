#include "Simulation.hpp"

#include <cstdio>


int main(int argc, char **argv)
{
	if (argc == 2) {
		RayTracer::Simulation sim((std::string) {argv[1]});
		try {
			sim.startSimulation();
		} catch (const RayTracer::RayTracerError& e) {
			std::cerr << "Caught ray tracing error: " << e.what() << std::endl;
			return 84;
		}
	}
}