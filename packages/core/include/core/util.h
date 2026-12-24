#pragma once

#include <algorithm>
#include <concepts>
#include <functional>
#include <ranges>

#include <core/compare.h>
#include <core/math.h>
#include <core/span_heap.h>
#include <core/util.h>

namespace core {

template <std::ranges::input_range R, typename T = std::ranges::range_value_t<R>>
  requires std::same_as<std::ranges::range_value_t<R>, T>
inline constexpr void bulk_heap_points(SpanHeap<T>& heap, R&& range, const vec2& target, Scalar radius_squared) {
  for (const vec2& point : range) {
    const Scalar distance_sq = target.distance_squared(point);
    if (::core::compare::intersection_comparator_t::greater_v(distance_sq, radius_squared)) {
      continue;
    }
    heap.add(point, distance_sq);
  }
}

} // namespace core
