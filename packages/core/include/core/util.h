#pragma once

#include <algorithm>
#include <concepts>
#include <cstdint>
#include <functional>
#include <ranges>
#include <utility>

#include <core/compare.h>
#include <core/math.h>
#include <core/span_heap.h>
#include <core/util.h>

namespace core {

namespace detail {

struct enumerate_u32_fn final : std::ranges::range_adaptor_closure<enumerate_u32_fn> {
  template <std::ranges::viewable_range R>
  constexpr auto operator()(R&& r) const {
    return std::views::zip(std::views::iota(std::uint32_t{0}), std::forward<R>(r));
  }
};

} // namespace detail

/// @brief View Adapter, replacement for std::views::enumerate which yields `uint32_t` indices.
inline constexpr detail::enumerate_u32_fn enumerate_u32{};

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
