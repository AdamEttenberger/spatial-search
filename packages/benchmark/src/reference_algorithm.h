#pragma once

#include <cstddef>
#include <span>
#include <string_view>
#include <vector>

#include <api/api.h>
#include <core/math.h>

#include <uniform_grid/algorithm.h> // arbitrarily selected reference implementation.

#include "util.h"

namespace algorithm_benchmark {

struct ReferenceAlgorithm final : private api::Algorithm {
  ReferenceAlgorithm(const std::span<const core::vec2> points) { setup(points); }
  ~ReferenceAlgorithm() override { teardown(); }

  std::vector<Scalar> solve(const Circle& target, std::size_t query_limit) {
    std::vector<vec2> output(query_limit);
    const std::size_t found = query(target, std::span(output));
    return compute_sorted_distances(target.origin, std::span(output.begin(), found));
  }

 private:
  std::string_view name() const override { return "ReferenceAlgorithm"; }
  void setup(const std::span<const vec2> points) override { impl.setup(points); }
  void teardown() override { impl.teardown(); }
  std::size_t query(const Circle& target, const std::span<vec2> results) override {
    return impl.query(target, results);
  }

  uniform_grid::UniformGridAlgorithm impl;
};

} // namespace algorithm_benchmark
