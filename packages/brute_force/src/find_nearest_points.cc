#include <brute_force/find_nearest_points.h>

#include <cstddef>
#include <span>

#include <core/heap.h>
#include <core/math.h>

namespace brute_force {

std::size_t find_nearest_points(const std::span<const vec2> points, const Circle& target,
                                const std::span<vec2> output) noexcept {
  if (output.empty()) {
    return 0;
  }
  core::Heap<vec2> heap(output.size());
  for (vec2 point : points) {
    const Scalar distance_sq = target.origin.distance_squared(point);
    if (distance_sq > target.radius_squared()) {
      continue;
    }
    heap.add(point, distance_sq);
  }
  return heap.copy(output);
}

} // namespace brute_force
