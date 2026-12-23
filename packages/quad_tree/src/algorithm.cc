#include <api/api.h>
#include <quad_tree/quad_tree.h>

extern "C" void register_quad_tree(api::Registry& registry) { registry.add<quad_tree::FlatQuadTree>(); }
