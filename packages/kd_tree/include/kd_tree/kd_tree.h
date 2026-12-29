#pragma once

#include <cstddef>
#include <cstdint>
#include <generator>
#include <limits>
#include <span>
#include <vector>

#include <core/math.h>
#include <core/span_heap.h>
#include <core/spatial_search.h>

namespace kd_tree {

struct KDNode final {
  Rect bounds;
  /// @brief Index of the first of 2 consecutive child nodes. (0 == is_leaf)
  uint32_t first_child = 0;
  uint32_t begin_point = 0;
  uint32_t end_point = 0;
  Scalar median = std::numeric_limits<Scalar>::signaling_NaN();
};

struct FlatKDTree : core::SpatialSearchBase {
  [[nodiscard]] static constexpr std::string_view algorithm_name() noexcept { return "FlatKDTree"; }

  explicit FlatKDTree(std::span<const vec2> values) noexcept;
  FlatKDTree(const FlatKDTree&) = delete;
  FlatKDTree& operator=(const FlatKDTree&) = delete;
  FlatKDTree(FlatKDTree&&) noexcept = default;
  FlatKDTree& operator=(FlatKDTree&&) noexcept = default;
  ~FlatKDTree() noexcept override;

 protected:
  void query_impl(const Circle& target, core::SpanHeap<vec2>& output_heap) const noexcept;

 private:
  [[nodiscard]] const Rect& bounds() const noexcept;

  [[nodiscard]] Scalar find_median(std::span<vec2> points, std::size_t axis) noexcept;
  void subdivide(uint32_t node_index, uint32_t depth) noexcept;

  std::vector<vec2> points_;
  std::vector<KDNode> nodes_;
};

} // namespace kd_tree
