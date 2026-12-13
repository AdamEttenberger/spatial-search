#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <functional>
#include <memory>
#include <numeric>
#include <ranges>
#include <span>

#include <api/api.h>
#include <core/heap.h>

#include <uniform_grid/grid.h>

namespace uniform_grid {

using namespace api;

struct UniformGridAlgorithm final : public Algorithm {
  ~UniformGridAlgorithm() override = default;

  std::string_view name() const override { return "UniformGridAlgorithm"; }

  void setup(const std::span<const vec2> points) override { grid.emplace(points); }
  void teardown() override { grid.reset(); }

  std::size_t query(const Circle& target, const std::span<vec2> results) override {
    return grid->find_nearest_points(target, results);
  }

 private:
  std::optional<Grid> grid;
};

} // namespace uniform_grid

extern "C" void register_uniform_grid(api::Registry& registry) { registry.add<uniform_grid::UniformGridAlgorithm>(); }
