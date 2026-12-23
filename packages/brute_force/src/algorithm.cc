#include <api/api.h>
#include <brute_force/brute_force.h>

extern "C" void register_brute_force(api::Registry& registry) { registry.add<brute_force::BruteForce>(); }
