#pragma once

#include <cstddef>
#include <generator>
#include <span>

#include <api/api.h>
#include <core/buffer.h>

namespace uniform_grid {

using namespace api;

struct GridCell final {
  GridCell(const std::span<vec2> points, Rect bounds, std::size_t x, std::size_t y)
      : points(points)
      , bounds(bounds)
      , x(x)
      , y(y) {}
  GridCell(const GridCell&) = delete;
  GridCell& operator=(const GridCell&) = delete;
  GridCell(GridCell&&) = delete;
  GridCell& operator=(GridCell&&) = delete;
  ~GridCell() = default;

  const std::span<vec2> points;
  Rect bounds;
  std::size_t x;
  std::size_t y;
};

/// @brief Bounding uniform grid which containing all points.
struct Grid final {
  explicit Grid(const std::span<const vec2> values) noexcept;

  /// @return Iterator to collect the nearest vec2 points that intersect the `target`, starting from the hit GridCells
  /// and expanding out in rings. Results are not guaranteed to be in nearest order.
  /// @return Generator which yields the nearest `limit` vec2 within `target`.
  [[nodiscard]] std::size_t find_nearest_points(const Circle& target, const std::span<vec2> output) const noexcept;

 private:
  [[nodiscard]] std::size_t cell_x(Scalar value) const noexcept;
  [[nodiscard]] std::size_t cell_y(Scalar value) const noexcept;
  [[nodiscard]] std::size_t cell_index(std::size_t x, std::size_t y) const noexcept;
  [[nodiscard]] std::size_t cell_index(const vec2& p) const noexcept;

  [[nodiscard]] const GridCell& get_cell(std::size_t index) const noexcept;
  [[nodiscard]] const GridCell& get_cell(std::size_t x, std::size_t y) const noexcept;
  [[nodiscard]] const GridCell& get_cell(const vec2& p) const noexcept;

  /// @return The minimum bounding box containing all points in the Grid.
  [[nodiscard]] const Rect& bounds() const noexcept;

  /// @return Iterator to collect all GridCells that intersect the `target`, starting from the hit GridCells and
  /// expanding out in rings.
  /// @return Generator which yields pairs of GridCell and the minimum distance between the cell and `target`.
  [[nodiscard]] std::generator<std::pair<const GridCell&, Scalar>> find_cells(const Circle& target) const noexcept;

  core::Buffer<vec2> points_;
  core::Buffer<GridCell> cells_;

  Rect area_;
  Scalar cellsize_;
  Scalar inverse_cellsize_;
  std::size_t columns_;
  std::size_t rows_;
};

} // namespace uniform_grid
