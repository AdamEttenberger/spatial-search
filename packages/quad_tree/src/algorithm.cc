#include <quad_tree/algorithm.h>

#include <cstddef>
#include <span>
#include <string_view>

#include <core/math.h>

namespace quad_tree {

FlatQuadTreeAlgorithm::~FlatQuadTreeAlgorithm() = default;

std::string_view FlatQuadTreeAlgorithm::name() const { return "FlatQuadTreeAlgorithm"; }

void FlatQuadTreeAlgorithm::setup(std::span<const vec2> points) { tree_.emplace(points); }
void FlatQuadTreeAlgorithm::teardown() { tree_.reset(); }

std::size_t FlatQuadTreeAlgorithm::query(const Circle& target, std::span<vec2> results) {
  return tree_->find_nearest_points(target, results);
}

} // namespace quad_tree

extern "C" void register_quad_tree(api::Registry& registry) { registry.add<quad_tree::FlatQuadTreeAlgorithm>(); }
