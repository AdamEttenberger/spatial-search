#include <quad_tree/quad_tree.h>

#include <algorithm>
#include <cassert>
#include <cmath>
#include <cstddef>
#include <limits>
#include <ranges>

#include <core/core.h>

namespace quad_tree {

namespace {

constexpr uint32_t MAX_LEAF_POINTS = 64;
constexpr uint32_t MAX_DEPTH = 16;

} // namespace

FlatQuadTree::FlatQuadTree(std::span<const vec2> values) noexcept
    : points_(std::from_range, values) {
  assert(values.size() < std::numeric_limits<uint32_t>::max());
  Rect bounds;
  for (const vec2& p : values) {
    bounds.expandToInclude(p);
  }
  nodes_.emplace_back(
    /*bounds=*/bounds,
    /*first_child=*/0,
    /*begin_point=*/0,
    /*end_point=*/static_cast<uint32_t>(points_.size()));
  subdivide(0, 0);
}

const Rect& FlatQuadTree::bounds() const noexcept { return nodes_.front().bounds; }

std::size_t FlatQuadTree::find_nearest_points(const Circle& target, std::span<vec2> output) const noexcept {
  if (output.empty() || !bounds().intersects(target)) {
    return 0;
  }

  Heap<vec2> heap(output.size());
  std::vector<uint32_t> pending = {0};
  while (!pending.empty()) {
    const QuadNode& node = nodes_[pending.back()];
    pending.pop_back();

    const Scalar min_distance_to_node = node.bounds.clamp(target.origin).distance_squared(target.origin);
    if (heap.full() && min_distance_to_node > heap.top_priority()) {
      continue;
    }

    if (node.first_child) {
      for (uint32_t index : std::views::iota(node.first_child, node.first_child + 4)) {
        const QuadNode& child = nodes_[index];
        const Scalar min_distance_to_child = child.bounds.clamp(target.origin).distance_squared(target.origin);
        if (min_distance_to_child > target.radius_squared()) {
          continue;
        }
        pending.emplace_back(index);
      }
      continue;
    }
    for (uint32_t index : std::views::iota(node.begin_point, node.end_point)) {
      const vec2& point = points_[index];
      const Scalar distance_sq = target.origin.distance_squared(point);
      if (distance_sq > target.radius_squared()) {
        continue;
      }
      heap.add(point, distance_sq);
    }
  }
  return heap.copy(output);
}

void FlatQuadTree::subdivide(uint32_t node_index, uint32_t depth) noexcept {
  QuadNode& node = nodes_[node_index];
  if (node.end_point - node.begin_point <= MAX_LEAF_POINTS || depth >= MAX_DEPTH) {
    return;
  }
  const vec2 mid = node.bounds.center();
  const auto begin = points_.begin() + node.begin_point;
  const auto end = points_.begin() + node.end_point;

  //   1 | 0
  //  -------
  //   2 | 3
  //
  // begin xmid1   ymid    xmid2   end
  // |       |       |       |       |
  // [  ...Q0,  ...Q1,  ...Q2,  ...Q3]
  //  x>=,y>=| x<,y>=| x<,y< | x>=,y<

  const auto ymid = std::partition(begin, end, [&mid](const vec2& point) {
    return point.y >= mid.y;
  });
  const auto xmid1 = std::partition(begin, ymid, [&mid](const vec2& point) {
    return point.x >= mid.x;
  });
  const auto xmid2 = std::partition(ymid, end, [&mid](const vec2& point) {
    return point.x < mid.x;
  });
  const uint32_t first_child = static_cast<uint32_t>(nodes_.size());
  node.first_child = first_child;
  const Rect bounds = node.bounds;

  const uint32_t part_begin = node.begin_point;
  const uint32_t part_lower = part_begin + static_cast<uint32_t>(std::distance(begin, xmid1));
  const uint32_t part_mid = part_begin + static_cast<uint32_t>(std::distance(begin, ymid));
  const uint32_t part_upper = part_begin + static_cast<uint32_t>(std::distance(begin, xmid2));
  const uint32_t part_end = node.end_point;

  nodes_.emplace_back(
    /*bounds=*/Rect{mid.x, mid.y, bounds.xmax, bounds.ymax},
    /*first_child=*/0,
    /*begin_point=*/part_begin,
    /*end_point=*/part_lower);
  nodes_.emplace_back(
    /*bounds=*/Rect{bounds.xmin, mid.y, mid.x, bounds.ymax},
    /*first_child=*/0,
    /*begin_point=*/part_lower,
    /*end_point=*/part_mid);
  nodes_.emplace_back(
    /*bounds=*/Rect{bounds.xmin, bounds.ymin, mid.x, mid.y},
    /*first_child=*/0,
    /*begin_point=*/part_mid,
    /*end_point=*/part_upper);
  nodes_.emplace_back(
    /*bounds=*/Rect{mid.x, bounds.ymin, bounds.xmax, mid.y},
    /*first_child=*/0,
    /*begin_point=*/part_upper,
    /*end_point=*/part_end);

  for (uint32_t offset : std::views::iota(0, 4)) {
    subdivide(first_child + offset, depth + 1);
  }
}

} // namespace quad_tree
