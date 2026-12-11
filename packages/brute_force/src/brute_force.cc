#include <brute_force/brute_force.h>

#include <cstddef>
#include <span>

#include <api/api.h>
#include <core/heap.h>

namespace brute_force {

std::size_t find_nearest_points(const std::span<const api::vec2> points, const api::Circle& target,
                                const std::span<api::vec2> output) noexcept {
  if (output.empty()) {
    return 0;
  }
  core::Heap<api::vec2> heap(output.size());
  for (api::vec2 point : points) {
    const api::Scalar distance_sq = target.origin.distance_squared(point);
    if (distance_sq > target.radius_squared()) {
      continue;
    }
    heap.add(point, distance_sq);
  }
  return heap.copy(output);
}

} // namespace brute_force
