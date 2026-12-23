#include <quad_tree/algorithm.h>

#include <cstddef>
#include <span>
#include <string_view>

#include <core/math.h>

namespace quad_tree {

FlatQuadTreeAlgorithm::~FlatQuadTreeAlgorithm() = default;

std::string_view FlatQuadTreeAlgorithm::name() const { return "FlatQuadTreeAlgorithm"; }

void FlatQuadTreeAlgorithm::setup(std::span<const vec2> points) { impl_.emplace(points); }
void FlatQuadTreeAlgorithm::teardown() { impl_.reset(); }

std::size_t FlatQuadTreeAlgorithm::query(const Circle& target, std::span<vec2> results) {
  return impl_->query_unordered(target, results);
}

} // namespace quad_tree

extern "C" void register_quad_tree(api::Registry& registry) { registry.add<quad_tree::FlatQuadTreeAlgorithm>(); }
