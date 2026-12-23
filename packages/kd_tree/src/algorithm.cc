#include <api/api.h>
#include <kd_tree/kd_tree.h>

extern "C" void register_kd_tree(api::Registry& registry) { registry.add<kd_tree::FlatKDTree>(); }
