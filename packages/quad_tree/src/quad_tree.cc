#include <quad_tree/quad_tree.h>

#include <algorithm>
#include <cassert>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <ranges>
#include <vector>

#include <core/core.h>

namespace quad_tree {

namespace {

constexpr uint32_t MAX_LEAF_POINTS = 64;
constexpr uint32_t MAX_DEPTH = 16;

} // namespace

FlatQuadTree::FlatQuadTree(std::span<const vec2> values) noexcept
    : points_(values.begin(), values.end()) {
  assert(values.size() < std::numeric_limits<uint32_t>::max());
  nodes_.emplace_back(
    /*bounds=*/Rect::boundingRect(points_),
    /*first_child=*/0,
    /*begin_point=*/0,
    /*end_point=*/static_cast<uint32_t>(points_.size()));
  subdivide(0, 0);
}

std::size_t FlatQuadTree::query_unordered(const Circle& target, std::span<vec2> output) const noexcept {
  query_heap_.reset(output);
  query_impl(query_heap_, target);
  return query_heap_.release();
}

std::size_t FlatQuadTree::query_ordered(const Circle& target, std::span<vec2> output) const noexcept {
  query_heap_.reset(output);
  query_impl(query_heap_, target);
  return query_heap_.sort_and_release();
}

void FlatQuadTree::query_impl(core::SpanHeap<vec2>& heap, const Circle& target) const noexcept {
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

    const QuadNode& node = nodes_[current.index];
    if (node.first_child) {
      const std::size_t first_viable_child = pending.size();
      for (uint32_t index : std::views::iota(node.first_child, node.first_child + 4)) {
        const QuadNode& child = nodes_[index];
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
      const std::size_t viable_child_count = pending.size() - first_viable_child;
      if (viable_child_count > 1) {
        std::ranges::sort(std::span(pending).subspan(first_viable_child, viable_child_count),
                          [](const Pending& a, const Pending& b) {
                            return a.min_distance_sq > b.min_distance_sq;
                          });
      }
      continue;
    }
    core::bulk_heap_points(heap, std::span(points_.begin() + node.begin_point, points_.begin() + node.end_point),
                           target.origin, radius_squared);
  }
}

const Rect& FlatQuadTree::bounds() const noexcept { return nodes_.front().bounds; }

void FlatQuadTree::subdivide(uint32_t node_index, uint32_t depth) noexcept {
  const QuadNode node = nodes_[node_index];
  if (node.end_point - node.begin_point <= MAX_LEAF_POINTS || depth >= MAX_DEPTH) {
    return;
  }
  const uint32_t first_child = static_cast<uint32_t>(nodes_.size());
  nodes_[node_index].first_child = first_child;
  const Rect bounds = node.bounds;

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
