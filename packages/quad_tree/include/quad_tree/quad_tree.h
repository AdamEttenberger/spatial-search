#pragma once

#include <cstddef>
#include <cstdint>
#include <generator>
#include <span>
#include <vector>

#include <core/math.h>
#include <core/span_heap.h>

namespace quad_tree {

struct QuadNode final {
  Rect bounds;
  /// @brief Index of the first of 4 consecutive quadrant child nodes. (0 == is_leaf)
  uint32_t first_child = 0;
  uint32_t begin_point = 0;
  uint32_t end_point = 0;
};

struct FlatQuadTree final {
  explicit FlatQuadTree(std::span<const vec2> values) noexcept;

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

  [[nodiscard]] const Rect& bounds() const noexcept;

  void subdivide(uint32_t node_index, uint32_t depth) noexcept;

  std::vector<vec2> points_;
  std::vector<QuadNode> nodes_;

  mutable core::SpanHeap<vec2> query_heap_;
};

} // namespace quad_tree
