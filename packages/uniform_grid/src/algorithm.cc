#include <api/api.h>
#include <uniform_grid/uniform_grid.h>

extern "C" void register_uniform_grid(api::Registry& registry) { registry.add<uniform_grid::UniformGrid>(); }
