#include <brute_force/brute_force.h>

#include <cstddef>
#include <span>

#include <core/math.h>
#include <core/span_heap.h>
#include <core/util.h>

namespace brute_force {

BruteForce::BruteForce(std::span<const vec2> values) noexcept
    : points_(values.begin(), values.end()) {}

std::size_t BruteForce::query_unordered(const Circle& target, std::span<vec2> output) const noexcept {
  query_heap_.reset(output);
  query_impl(query_heap_, target);
  return query_heap_.release();
}

std::size_t BruteForce::query_ordered(const Circle& target, std::span<vec2> output) const noexcept {
  query_heap_.reset(output);
  query_impl(query_heap_, target);
  return query_heap_.sort_and_release();
}

void BruteForce::query_impl(core::SpanHeap<vec2>& heap, const Circle& target) const noexcept {
  if (!heap.capacity()) {
    return;
  }
  core::bulk_heap_points(heap, points_, target.origin, target.radius_squared());
}

} // namespace brute_force
