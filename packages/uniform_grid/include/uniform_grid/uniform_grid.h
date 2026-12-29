#pragma once

#include <generator>
#include <span>
#include <utility>
#include <vector>

#include <core/math.h>
#include <core/span_heap.h>
#include <core/spatial_search.h>
#include <core/util.h>

namespace uniform_grid {

struct GridCell final {
  GridCell(const Rect& bounds, uint32_t x, uint32_t y, uint32_t begin_point, uint32_t count_point)
      : bounds(bounds)
      , x(x)
      , y(y)
      , begin_point(begin_point)
      , count_point(count_point) {}
  GridCell(const GridCell&) = delete;
  GridCell& operator=(const GridCell&) = delete;
  GridCell(GridCell&& other) noexcept { operator=(std::move(other)); }
  GridCell& operator=(GridCell&& other) noexcept {
    bounds = std::exchange(other.bounds, {});
    x = std::exchange(other.x, {});
    y = std::exchange(other.y, {});
    begin_point = std::exchange(other.begin_point, {});
    count_point = std::exchange(other.count_point, {});
    return *this;
  }
  ~GridCell() noexcept = default;

  Rect bounds{};
  uint32_t x{};
  uint32_t y{};
  uint32_t begin_point{};
  uint32_t count_point{};
};

/// @brief Bounded uniform grid for a range of static points.
struct UniformGrid : core::SpatialSearchBase {
  [[nodiscard]] static constexpr std::string_view algorithm_name() noexcept { return "UniformGrid"; }

  /// @brief Groups the provided points into gridcells.
  /// @param values Points to **copy** into the Grid.
  explicit UniformGrid(std::span<const vec2> values) noexcept;
  UniformGrid(const UniformGrid&) = delete;
  UniformGrid& operator=(const UniformGrid&) = delete;
  UniformGrid(UniformGrid&&) noexcept;
  UniformGrid& operator=(UniformGrid&&) noexcept;
  ~UniformGrid() noexcept override;

 protected:
  void query_impl(const Circle& target, core::SpanHeap<vec2>& output_heap) const noexcept;

 private:
  [[nodiscard]] uint32_t cell_x(Scalar value) const noexcept;
  [[nodiscard]] uint32_t cell_y(Scalar value) const noexcept;
  [[nodiscard]] uint32_t cell_index(uint32_t x, uint32_t y) const noexcept;
  [[nodiscard]] uint32_t cell_index(const vec2& p) const noexcept;

  [[nodiscard]] const GridCell& get_cell(uint32_t index) const noexcept;
  [[nodiscard]] const GridCell& get_cell(uint32_t x, uint32_t y) const noexcept;
  [[nodiscard]] const GridCell& get_cell(const vec2& p) const noexcept;

  /// @return Iterator to collect all GridCells that intersect the `target`.
  /// @return Generator which yields pairs of GridCell and the minimum distance between the cell and `target`.
  [[nodiscard]] std::generator<std::pair<const GridCell&, Scalar>> find_cells(const Circle& target) const noexcept;

  std::vector<vec2> points_;
  std::vector<GridCell> cells_;

  /// @brief The minimum bounding box containing all points in the Grid.
  Rect bounds_{};
  /// @brief The square dimensions of each gridcell.
  Scalar cellsize_{};
  /// @brief The number of GridCell columns.
  uint32_t columns_{};
  /// @brief The number of GridCell rows.
  uint32_t rows_{};
};

} // namespace uniform_grid
