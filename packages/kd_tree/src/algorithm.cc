#include <kd_tree/algorithm.h>

#include <cstddef>
#include <span>
#include <string_view>

#include <core/math.h>

namespace kd_tree {

FlatKDTreeAlgorithm::~FlatKDTreeAlgorithm() = default;

std::string_view FlatKDTreeAlgorithm::name() const { return "FlatKDTreeAlgorithm"; }

void FlatKDTreeAlgorithm::setup(std::span<const vec2> points) { tree_.emplace(points); }
void FlatKDTreeAlgorithm::teardown() { tree_.reset(); }

std::size_t FlatKDTreeAlgorithm::query(const Circle& target, std::span<vec2> results) {
  return tree_->find_nearest_points(target, results);
}

} // namespace kd_tree

extern "C" void register_kd_tree(api::Registry& registry) { registry.add<kd_tree::FlatKDTreeAlgorithm>(); }
