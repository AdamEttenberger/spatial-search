#pragma once

#include <cstddef>
#include <generator>
#include <span>
#include <vector>

#include <core/math.h>

namespace quad_tree {

struct QuadNode final {
  Rect bounds;
  /// @brief Index of the first of 4 consecutive quadrant child nodes.
  uint32_t first_child = 0;
  uint32_t begin_point = 0;
  uint32_t end_point = 0;
};

struct FlatQuadTree final {
  explicit FlatQuadTree(std::span<const vec2> values) noexcept;

  [[nodiscard]] const Rect& bounds() const noexcept;

  /// @return Collects the nearest vec2 points that intersect the `target`. Results are not guaranteed to
  /// be in nearest order.
  /// @return Generator which yields the nearest `limit` vec2 within `target`.
  [[nodiscard]] std::size_t find_nearest_points(const Circle& target, std::span<vec2> output) const noexcept;

 private:
  void subdivide(uint32_t node_index, uint32_t depth) noexcept;

  std::vector<vec2> points_;
  std::vector<QuadNode> nodes_;
};

} // namespace quad_tree
