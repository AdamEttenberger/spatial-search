#include <kd_tree/kd_tree.h>

#include <algorithm>
#include <cassert>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <ranges>
#include <vector>

#include <core/core.h>

namespace kd_tree {

namespace {

constexpr uint32_t MAX_LEAF_POINTS = 64;
constexpr uint32_t MAX_DEPTH = 16;

} // namespace

FlatKDTree::FlatKDTree(std::span<const vec2> values) noexcept
    : points_(values.begin(), values.end()) {
  assert(values.size() < std::numeric_limits<uint32_t>::max());
  nodes_.emplace_back(
    /*bounds=*/Rect::boundingRect(points_),
    /*first_child=*/0,
    /*begin_point=*/0,
    /*end_point=*/static_cast<uint32_t>(points_.size()),
    /*median=*/std::numeric_limits<Scalar>::signaling_NaN());
  subdivide(0, 0);
}

std::size_t FlatKDTree::query_unordered(const Circle& target, std::span<vec2> output) const noexcept {
  query_heap_.reset(output);
  query_impl(query_heap_, target);
  return query_heap_.release();
}

std::size_t FlatKDTree::query_ordered(const Circle& target, std::span<vec2> output) const noexcept {
  query_heap_.reset(output);
  query_impl(query_heap_, target);
  return query_heap_.sort_and_release();
}

void FlatKDTree::query_impl(core::SpanHeap<vec2>& heap, const Circle& target) const noexcept {
  if (!heap.capacity() || !bounds().intersects(target)) {
    return;
  }

  struct Pending final {
    uint32_t index{};
    Scalar min_distance_sq{};
  };

  std::vector<Pending> pending = {{0, 0.0_scalar}};
  const Scalar radius_squared = target.radius_squared();
  while (!pending.empty()) {
    const Pending current = pending.back();
    pending.pop_back();

    if (heap.should_prune_group(current.min_distance_sq)) {
      continue;
    }

    const KDNode& node = nodes_[current.index];
    if (node.first_child) {
      const std::size_t first_viable_child = pending.size();
      for (uint32_t index : std::views::iota(node.first_child, node.first_child + 2)) {
        const KDNode& child = nodes_[index];
        if (child.begin_point == child.end_point) {
          continue;
        }
        const Scalar min_distance_sq = child.bounds.clamp(target.origin).distance_squared(target.origin);
        if (core::approx_greater(min_distance_sq, radius_squared)) {
          continue;
        }
        if (heap.should_prune_group(min_distance_sq)) {
          continue;
        }
        pending.emplace_back(index, min_distance_sq);
      }
      // Order to place nearer cells at the back of the queue to process approximately in
      // the order closest to the target.
      if ((pending.size() - first_viable_child == 2)
          && pending[first_viable_child].min_distance_sq
          < pending[first_viable_child + 1].min_distance_sq) {
        std::swap(pending[first_viable_child], pending[first_viable_child + 1]);
      }
      continue;
    }
    core::bulk_heap_points(heap, std::span(points_.begin() + node.begin_point, points_.begin() + node.end_point),
                           target.origin, radius_squared);
  }
}

const Rect& FlatKDTree::bounds() const noexcept { return nodes_.front().bounds; }

Scalar FlatKDTree::find_median(std::span<vec2> points, std::size_t axis) noexcept {
  const auto middle = points.begin() + (points.size() / 2);
  std::nth_element(points.begin(), middle, points.end(), [axis](const vec2& a, const vec2& b) {
    return a[axis] < b[axis];
  });
  return (*middle)[axis];
}

void FlatKDTree::subdivide(uint32_t node_index, uint32_t depth) noexcept {
  const KDNode node = nodes_[node_index];
  if (node.end_point - node.begin_point <= MAX_LEAF_POINTS || depth >= MAX_DEPTH) {
    return;
  }
  const std::size_t axis = depth & 1uz;
  const auto begin = points_.begin() + node.begin_point;
  const auto end = points_.begin() + node.end_point;
  const uint32_t first_child = static_cast<uint32_t>(nodes_.size());
  const Scalar median = find_median(std::span(begin, end), axis);
  nodes_[node_index].first_child = first_child;
  nodes_[node_index].median = median;

  const auto split = std::partition(begin, end, [median, axis](const vec2& point) {
    return point[axis] < median;
  });

  Rect bounds_lower = node.bounds;
  Rect bounds_upper = node.bounds;
  if (axis == 0) {
    bounds_lower.xmax = median;
    bounds_upper.xmin = median;
  } else {
    bounds_lower.ymax = median;
    bounds_upper.ymin = median;
  }

  const uint32_t part_begin = node.begin_point;
  const uint32_t part_split = part_begin + static_cast<uint32_t>(std::distance(begin, split));
  const uint32_t part_end = node.end_point;

  nodes_.emplace_back(
    /*bounds=*/bounds_lower,
    /*first_child=*/0,
    /*begin_point=*/part_begin,
    /*end_point=*/part_split,
    /*median=*/std::numeric_limits<Scalar>::signaling_NaN());
  nodes_.emplace_back(
    /*bounds=*/bounds_upper,
    /*first_child=*/0,
    /*begin_point=*/part_split,
    /*end_point=*/part_end,
    /*median=*/std::numeric_limits<Scalar>::signaling_NaN());

  for (uint32_t offset : std::views::iota(0, 2)) {
    subdivide(first_child + offset, depth + 1);
  }
}

} // namespace kd_tree
