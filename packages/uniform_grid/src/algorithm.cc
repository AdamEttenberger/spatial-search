#include <uniform_grid/algorithm.h>

#include <cstddef>
#include <span>
#include <string_view>

#include <core/math.h>

namespace uniform_grid {

UniformGridAlgorithm::~UniformGridAlgorithm() = default;

std::string_view UniformGridAlgorithm::name() const { return "UniformGridAlgorithm"; }

void UniformGridAlgorithm::setup(const std::span<const vec2> points) { grid.emplace(points); }
void UniformGridAlgorithm::teardown() { grid.reset(); }

std::size_t UniformGridAlgorithm::query(const Circle& target, const std::span<vec2> results) {
  return grid->find_nearest_points(target, results);
}

} // namespace uniform_grid

extern "C" void register_uniform_grid(api::Registry& registry) { registry.add<uniform_grid::UniformGridAlgorithm>(); }
