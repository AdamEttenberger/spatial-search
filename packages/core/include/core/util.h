#pragma once

#include <algorithm>
#include <concepts>
#include <functional>
#include <ranges>

#include <core/math.h>
#include <core/span_heap.h>
#include <core/util.h>

namespace core {

template <std::ranges::input_range R, typename T = std::ranges::range_value_t<R>, typename P = Scalar,
          typename Comp = std::ranges::less>
  requires std::same_as<std::ranges::range_value_t<R>, T> && std::strict_weak_order<Comp, P, P>
inline constexpr void bulk_heap_points(SpanHeap<T, P, Comp>& heap, R&& range, const vec2& target,
                                       Scalar radius_squared) {
  for (const vec2& point : range) {
    const Scalar distance_sq = target.distance_squared(point);
    if (core::approx_greater(distance_sq, radius_squared)) {
      continue;
    }
    heap.add(point, distance_sq);
  }
}

} // namespace core
