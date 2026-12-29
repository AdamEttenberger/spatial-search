#include <uniform_grid/uniform_grid.h>

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <ranges>

#include <core/core.h>

namespace uniform_grid {

namespace {

constexpr std::size_t kMaxCellsInAxis = 200;

} // namespace

UniformGrid::UniformGrid(std::span<const vec2> values) noexcept
    : points_(values.size())
    , area_(Rect::boundingRect(values)) {
  const Scalar width = area_.width();
  const Scalar height = area_.height();
  cellsize_ = std::max(width, height) / kMaxCellsInAxis;
  if (cellsize_ == 0.0_scalar) {
    columns_ = 1uz;
    rows_ = 1uz;
  } else {
    columns_ = std::clamp(static_cast<std::size_t>(std::ceil(width / cellsize_)), 1uz, kMaxCellsInAxis);
    rows_ = std::clamp(static_cast<std::size_t>(std::ceil(height / cellsize_)), 1uz, kMaxCellsInAxis);
  }
  const std::size_t gridsize = columns_ * rows_;
  cells_.reserve(gridsize);

  std::vector<std::size_t> counts(gridsize, 0);
  // Compute how many Points each gridcell contains then point each cell to the appropriate range in `points_`.
  {
    for (const vec2& p : values) {
      ++counts[cell_index(p)];
    }
    auto cell_begin = points_.begin();
    for (const auto& [index, count] : counts | std::views::enumerate) {
      const std::size_t x = index % columns_;
      const std::size_t y = index / columns_;
      const Rect cell_bounds{
        std::fma(static_cast<Scalar>(x), cellsize_, area_.xmin),
        std::fma(static_cast<Scalar>(y), cellsize_, area_.ymin),
        std::fma(static_cast<Scalar>(x + 1), cellsize_, area_.xmin),
        std::fma(static_cast<Scalar>(y + 1), cellsize_, area_.ymin),
      };
      cells_.emplace_back(std::span{cell_begin, count}, cell_bounds, x, y);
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

UniformGrid::UniformGrid(UniformGrid&& other) noexcept { operator=(std::move(other)); }
UniformGrid& UniformGrid::operator=(UniformGrid&& other) noexcept {
  points_ = std::move(other.points_);
  cells_ = std::move(other.cells_);
  area_ = std::exchange(other.area_, {});
  cellsize_ = std::exchange(other.cellsize_, {});
  columns_ = std::exchange(other.columns_, {});
  rows_ = std::exchange(other.rows_, {});
  return *this;
}

UniformGrid::~UniformGrid() noexcept = default;

void UniformGrid::query_impl(const Circle& target, core::SpanHeap<vec2>& output_heap) const noexcept {
  if (!output_heap.capacity() || !bounds().intersects(target)) {
    return;
  }

  const Scalar radius_squared = target.radius_squared();
  for (const auto& [cell, min_distance_to_cell] : find_cells(target)) {
    if (output_heap.should_prune_group(min_distance_to_cell)) {
      continue;
    }
    core::bulk_heap_points(output_heap, cell.points, target.origin, radius_squared);
  }
}

const Rect& UniformGrid::bounds() const noexcept { return area_; }

std::size_t UniformGrid::cell_x(Scalar value) const noexcept {
  if (cellsize_ == 0.0_scalar || value <= area_.xmin) {
    return 0;
  }
  if (value >= area_.xmax) {
    return columns_ - 1;
  }
  return std::clamp(static_cast<std::size_t>(std::floor((value - area_.xmin) / cellsize_)), 0uz, columns_ - 1uz);
}
std::size_t UniformGrid::cell_y(Scalar value) const noexcept {
  if (cellsize_ == 0.0_scalar || value <= area_.ymin) {
    return 0;
  }
  if (value >= area_.ymax) {
    return rows_ - 1;
  }
  return std::clamp(static_cast<std::size_t>(std::floor((value - area_.ymin) / cellsize_)), 0uz, rows_ - 1uz);
}
std::size_t UniformGrid::cell_index(std::size_t x, std::size_t y) const noexcept { return x + (y * columns_); }
std::size_t UniformGrid::cell_index(const vec2& p) const noexcept { return cell_index(cell_x(p.x), cell_y(p.y)); }

const GridCell& UniformGrid::get_cell(std::size_t index) const noexcept { return cells_[index]; }
const GridCell& UniformGrid::get_cell(std::size_t x, std::size_t y) const noexcept { return cells_[cell_index(x, y)]; }
const GridCell& UniformGrid::get_cell(const vec2& p) const noexcept { return cells_[cell_index(p)]; }

std::generator<std::pair<const GridCell&, Scalar>> UniformGrid::find_cells(const Circle& target) const noexcept {
  if (!area_.intersects(target)) {
    co_return;
  }

  const GridCell& target_cell = get_cell(target.origin);
  const Rect target_bounds = target.bounds();

  const std::size_t xmin = cell_x(target_bounds.xmin);
  const std::size_t ymin = cell_y(target_bounds.ymin);
  const std::size_t xmax = cell_x(target_bounds.xmax);
  const std::size_t ymax = cell_y(target_bounds.ymax);

  const std::size_t left_distance = target_cell.x - xmin;
  const std::size_t right_distance = xmax - target_cell.x;
  const std::size_t bottom_distance = target_cell.y - ymin;
  const std::size_t top_distance = ymax - target_cell.y;
  const std::size_t max_rings = std::max({left_distance, right_distance, bottom_distance, top_distance});

  const Scalar radius_squared = target.radius_squared();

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
    if (cell.points.empty()) {
      continue;
    }
    const Scalar min_distance_to_cell = cell.bounds.clamp(target.origin).distance_squared(target.origin);
    if (::core::compare::intersection_comparator_t::greater_v(min_distance_to_cell, radius_squared)) {
      continue;
    }
    co_yield {cell, min_distance_to_cell};
  }
}

} // namespace uniform_grid
