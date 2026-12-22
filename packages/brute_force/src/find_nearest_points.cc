#include <brute_force/find_nearest_points.h>

#include <cstddef>
#include <span>

#include <core/math.h>
#include <core/span_heap.h>
#include <core/util.h>

namespace brute_force {

std::size_t find_nearest_points(std::span<const vec2> points, const Circle& target, std::span<vec2> output) noexcept {
  if (output.empty()) {
    return 0;
  }

  core::SpanHeap heap(output);
  const Scalar radius_squared = target.radius_squared();
  core::bulk_heap_points(heap, points, target.origin, radius_squared);
  return heap.size();
}

} // namespace brute_force
