#pragma once

#include <cstddef>
#include <cstdint>
#include <generator>
#include <span>
#include <vector>

#include <core/math.h>
#include <core/span_heap.h>
#include <core/spatial_search.h>

namespace quad_tree {

struct QuadNode final {
  Rect bounds;
  /// @brief Index of the first of 4 consecutive quadrant child nodes. (0 == is_leaf)
  uint32_t first_child = 0;
  uint32_t begin_point = 0;
  uint32_t end_point = 0;
};

struct FlatQuadTree : core::SpatialSearchBase {
  [[nodiscard]] static constexpr std::string_view algorithm_name() noexcept { return "FlatQuadTree"; }

  explicit FlatQuadTree(std::span<const vec2> values) noexcept;
  FlatQuadTree(const FlatQuadTree&) = delete;
  FlatQuadTree& operator=(const FlatQuadTree&) = delete;
  FlatQuadTree(FlatQuadTree&&) noexcept = default;
  FlatQuadTree& operator=(FlatQuadTree&&) noexcept = default;
  ~FlatQuadTree() noexcept override;

 protected:
  void query_impl(const Circle& target, core::SpanHeap<vec2>& output_heap) const noexcept;

 private:
  [[nodiscard]] const Rect& bounds() const noexcept;

  void subdivide(uint32_t node_index, uint32_t depth) noexcept;

  std::vector<vec2> points_;
  std::vector<QuadNode> nodes_;
};

} // namespace quad_tree
