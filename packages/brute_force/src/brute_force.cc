#include <brute_force/brute_force.h>

#include <cstddef>
#include <span>

#include <core/math.h>
#include <core/span_heap.h>
#include <core/util.h>

namespace brute_force {

BruteForce::BruteForce(std::span<const vec2> values) noexcept
    : points_(values.begin(), values.end())
    , bounds_(Rect::boundingRect(points_)) {}

BruteForce::~BruteForce() noexcept = default;

void BruteForce::query_impl(const Circle& target, core::SpanHeap<vec2>& output_heap) const noexcept {
  if (!output_heap.capacity() || !target.is_normalized() || !bounds_.intersects(target)) {
    return;
  }
  core::bulk_heap_points(output_heap, points_, target.origin, target.radius_squared());
}

} // namespace brute_force
