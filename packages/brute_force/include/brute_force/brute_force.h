#pragma once

#include <cstddef>
#include <span>

#include <core/math.h>
#include <core/span_heap.h>

namespace brute_force {

struct BruteForce final {
  explicit BruteForce(std::span<const vec2> values) noexcept;

  /// @brief Collects the nearest vec2 points that intersect the `target`, unordered.
  /// @param target The circular target area to search.
  /// @param output The output buffer to fill.
  /// @return The number of elements found.
  [[nodiscard]] std::size_t query_unordered(const Circle& target, std::span<vec2> output) const noexcept;

  /// @brief Collects the nearest vec2 points that intersect the `target`, ordered from nearest to furthest.
  /// @param target The circular target area to search.
  /// @param output The output buffer to fill.
  /// @return The number of elements found.
  [[nodiscard]] std::size_t query_ordered(const Circle& target, std::span<vec2> output) const noexcept;

 private:
  void query_impl(core::SpanHeap<vec2>& heap, const Circle& target) const noexcept;

  std::vector<vec2> points_;

  mutable core::SpanHeap<vec2> query_heap_;
};

} // namespace brute_force
