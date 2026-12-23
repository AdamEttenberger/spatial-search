#pragma once

#include <cstddef>
#include <cstdint>
#include <generator>
#include <limits>
#include <span>
#include <vector>

#include <core/math.h>
#include <core/span_heap.h>

namespace kd_tree {

struct KDNode final {
  Rect bounds;
  /// @brief Index of the first of 2 consecutive child nodes. (0 == is_leaf)
  uint32_t first_child = 0;
  uint32_t begin_point = 0;
  uint32_t end_point = 0;
  Scalar median = std::numeric_limits<Scalar>::signaling_NaN();
};

struct FlatKDTree final {
  explicit FlatKDTree(std::span<const vec2> values) noexcept;

  [[nodiscard]] const Rect& bounds() const noexcept;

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

  [[nodiscard]] Scalar find_median(std::span<vec2> points, std::size_t axis) noexcept;
  void subdivide(uint32_t node_index, uint32_t depth) noexcept;

  std::vector<vec2> points_;
  std::vector<KDNode> nodes_;

  mutable core::SpanHeap<vec2> query_heap_;
};

} // namespace kd_tree
