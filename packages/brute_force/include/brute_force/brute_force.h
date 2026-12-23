#pragma once

#include <cstddef>
#include <span>

#include <core/math.h>
#include <core/span_heap.h>
#include <core/spatial_search.h>

namespace brute_force {

struct BruteForce : core::SpatialSearchBase {
  explicit BruteForce(std::span<const vec2> values) noexcept;
  ~BruteForce() noexcept override;

 protected:
  [[nodiscard]] static constexpr std::string_view algorithm_name() noexcept { return "BruteForceAlgorithm"; }
  void query_impl(const Circle& target, core::SpanHeap<vec2>& output_heap) const noexcept;

 private:
  std::vector<vec2> points_;
};

} // namespace brute_force
