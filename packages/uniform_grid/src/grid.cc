#include <uniform_grid/grid.h>

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <ranges>

#include <api/api.h>
#include <core/heap.h>

namespace uniform_grid {

using namespace api;

namespace {

constexpr std::size_t kMaxCellsInAxis = 200;

} // namespace

Grid::Grid(const std::span<const vec2> values) noexcept
    : points_(values.size()) {
  for (const vec2& p : values) {
    area_.xmin = std::min(area_.xmin, p.x);
    area_.ymin = std::min(area_.ymin, p.y);
    area_.xmax = std::max(area_.xmax, p.x);
    area_.ymax = std::max(area_.ymax, p.y);
  }
  const Scalar width = area_.width();
  const Scalar height = area_.height();
  cellsize_ = std::max(width, height) / kMaxCellsInAxis;
  inverse_cellsize_ = 1.0_scalar / cellsize_;
  columns_ = static_cast<std::size_t>(std::floor(width * inverse_cellsize_)) + 1;
  rows_ = static_cast<std::size_t>(std::floor(height * inverse_cellsize_)) + 1;
  cells_ = core::Buffer<GridCell>(columns_ * rows_);

  core::Buffer<std::size_t> counts(cells_.capacity());
  // Compute how many Points each gridcell contains then point each cell to the appropriate range in `points_`.
  {
    std::ranges::fill(counts, 0);
    for (const vec2& p : values) {
      ++counts[cell_index(p)];
    }
    auto cell_begin = points_.begin();
    for (const auto& [index, count] : counts | std::views::enumerate) {
      const std::size_t cell_x = static_cast<std::size_t>(index % columns_);
      const std::size_t cell_y = static_cast<std::size_t>(index / columns_);
      const vec2 origin = area_.min() + (vec2::make({cell_x, cell_y}) * cellsize_);
      const Rect cell_bounds{origin.x, origin.y, origin.x + cellsize_, origin.y + cellsize_};
      cells_.construct_at(index, std::span{cell_begin, count}, cell_bounds, cell_x, cell_y);
      cell_begin += count;
    }
  }
  // Copy `values` into `points_` in gridcell order, so Points can be accessed contiguously from a single array rather
  // than managing a separate array for each gridcell.
  {
    std::ranges::fill(counts, 0);
    for (const vec2& p : values) {
      const std::size_t index = cell_index(p);
      std::size_t& offset = counts[index];
      cells_[index].points[offset] = p;
      ++offset;
    }
  }
}

std::size_t Grid::cell_x(Scalar value) const noexcept {
  return static_cast<std::size_t>(
    std::floor((std::clamp(value, area_.xmin, area_.xmax) - area_.xmin) * inverse_cellsize_));
}
std::size_t Grid::cell_y(Scalar value) const noexcept {
  return static_cast<std::size_t>(
    std::floor((std::clamp(value, area_.ymin, area_.ymax) - area_.ymin) * inverse_cellsize_));
}
std::size_t Grid::cell_index(std::size_t x, std::size_t y) const noexcept { return x + (y * columns_); }
std::size_t Grid::cell_index(const vec2& p) const noexcept { return cell_index(cell_x(p.x), cell_y(p.y)); }

const Rect& Grid::bounds() const noexcept { return area_; }

const GridCell& Grid::get_cell(std::size_t index) const noexcept { return cells_[index]; }
const GridCell& Grid::get_cell(std::size_t x, std::size_t y) const noexcept { return cells_[cell_index(x, y)]; }
const GridCell& Grid::get_cell(const vec2& p) const noexcept { return cells_[cell_index(p)]; }

std::generator<std::pair<const GridCell&, Scalar>> Grid::find_cells(const Circle& target) const noexcept {
  if (!area_.intersects(target)) {
    co_return;
  }

  const GridCell& target_cell = get_cell(target.origin);
  const Rect target_bounds = target.bounds();

  const std::size_t xmin = cell_x(target_bounds.xmin);
  const std::size_t xmax = cell_x(target_bounds.xmax);
  const std::size_t ymin = cell_y(target_bounds.ymin);
  const std::size_t ymax = cell_y(target_bounds.ymax);

  const std::size_t left_distance = target_cell.x - xmin;
  const std::size_t right_distance = xmax - target_cell.x;
  const std::size_t bottom_distance = target_cell.y - ymin;
  const std::size_t top_distance = ymax - target_cell.y;
  const std::size_t max_rings = std::max({left_distance, right_distance, bottom_distance, top_distance});

  const auto impl = [&]() -> std::generator<const GridCell&> {
    co_yield target_cell;
    for (std::size_t ring = 1; ring <= max_rings; ++ring) {
      const bool has_left = ring <= left_distance;
      const bool has_bottom = ring <= bottom_distance;
      const bool has_right = ring <= right_distance;
      const bool has_top = ring <= top_distance;

      const std::size_t left = (has_left) ? target_cell.x - ring : xmin;
      const std::size_t right = (has_right) ? target_cell.x + ring : xmax;
      const std::size_t bottom = (has_bottom) ? target_cell.y - ring : ymin;
      const std::size_t top = (has_top) ? target_cell.y + ring : ymax;

      const auto horizontal = std::views::iota(left, right + 1);
      const auto vertical = std::views::iota(has_bottom ? bottom + 1 : ymin, has_top ? top : ymax + 1);

      // Bottom Edge
      if (has_bottom) {
        for (std::size_t x : horizontal) {
          co_yield get_cell(x, bottom);
        }
      }
      // Top Edge
      if (has_top) {
        for (std::size_t x : horizontal) {
          co_yield get_cell(x, top);
        }
      }
      // Left Edge, excluding corners
      if (has_left) {
        for (std::size_t y : vertical) {
          co_yield get_cell(left, y);
        }
      }
      // Right Edge, excluding corners
      if (has_right) {
        for (std::size_t y : vertical) {
          co_yield get_cell(right, y);
        }
      }
    }
  };

  for (const GridCell& cell : impl()) {
    const Scalar min_distance_to_cell = cell.bounds.clamp(target.origin).distance_squared(target.origin);
    if (min_distance_to_cell > target.radius_squared()) {
      continue;
    }
    co_yield {cell, min_distance_to_cell};
  }
}

std::size_t Grid::find_nearest_points(const Circle& target, const std::span<vec2> output) const noexcept {
  if (output.empty() || !bounds().intersects(target)) {
    return 0;
  }

  core::Heap<vec2> heap(output.size());
  for (const auto& [cell, min_distance_to_cell] : find_cells(target)) {
    if (heap.full() && min_distance_to_cell > heap.top_priority()) {
      continue;
    }
    for (const vec2& point : cell.points) {
      const api::Scalar distance_sq = target.origin.distance_squared(point);
      if (distance_sq > target.radius_squared()) {
        continue;
      }
      heap.add(point, distance_sq);
    }
  }
  return heap.copy(output);
}

} // namespace uniform_grid
