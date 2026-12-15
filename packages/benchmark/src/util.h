#pragma once

#include <algorithm>
#include <span>
#include <vector>

#include <core/math.h>

namespace {

inline std::vector<Scalar> compute_sorted_distances(const vec2& target,
                                                    const std::span<const vec2> found_points) noexcept {
  std::vector<Scalar> sorted_distances;
  sorted_distances.reserve(found_points.size());
  for (const vec2& point : found_points) {
    sorted_distances.emplace_back(target.distance(point));
  }
  std::ranges::sort(sorted_distances);
  return sorted_distances;
}

} // namespace
