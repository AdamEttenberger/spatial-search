#pragma once

#include <cstddef>
#include <generator>
#include <span>
#include <vector>

#include <core/math.h>
#include <core/span_heap.h>

namespace uniform_grid {

struct GridCell final {
  GridCell(std::span<vec2> points, const Rect& bounds, std::size_t x, std::size_t y)
      : points(points)
      , bounds(bounds)
      , x(x)
      , y(y) {}
  GridCell(const GridCell&) = delete;
  GridCell& operator=(const GridCell&) = delete;
  GridCell(GridCell&&) = default;
  GridCell& operator=(GridCell&&) = default;
  ~GridCell() = default;

  std::span<vec2> points;
  Rect bounds;
  std::size_t x;
  std::size_t y;
};

/// @brief Bounded uniform grid for a range of static points.
struct Grid final {
  /// @brief Groups the provided points into gridcells.
  /// @param values Points to **copy** into the Grid.
  explicit Grid(std::span<const vec2> values) noexcept;

  /// @brief Collects the nearest vec2 points that intersect the `target`, unordered.
  /// @param target The circular target area to search.
  /// @param output The output buffer to fill.
  /// @return The number of elements found.
  [[nodiscard]] std::size_t query_unordered(const Circle& target, std::span<vec2> output) const noexcept;

  /// @brief Collects the nearest vec2 points that intersect the `target`, ordered from nearest to furthest.
  /// @param target The circular target area to search.
  /// @param output The output buffer to fill.
  /// @return The number of elements found.
  [[nodiscard]] std::size_t query_ordered(const Circle& target, std::span<vec2> output) const noexcept;

 private:
  void query_impl(core::SpanHeap<vec2>& heap, const Circle& target) const noexcept;

  /// @return The minimum bounding box containing all points in the Grid.
  [[nodiscard]] const Rect& bounds() const noexcept;

  [[nodiscard]] std::size_t cell_x(Scalar value) const noexcept;
  [[nodiscard]] std::size_t cell_y(Scalar value) const noexcept;
  [[nodiscard]] std::size_t cell_index(std::size_t x, std::size_t y) const noexcept;
  [[nodiscard]] std::size_t cell_index(const vec2& p) const noexcept;

  [[nodiscard]] const GridCell& get_cell(std::size_t index) const noexcept;
  [[nodiscard]] const GridCell& get_cell(std::size_t x, std::size_t y) const noexcept;
  [[nodiscard]] const GridCell& get_cell(const vec2& p) const noexcept;

  /// @return Iterator to collect all GridCells that intersect the `target`.
  /// @return Generator which yields pairs of GridCell and the minimum distance between the cell and `target`.
  [[nodiscard]] std::generator<std::pair<const GridCell&, Scalar>> find_cells(const Circle& target) const noexcept;

  std::vector<vec2> points_;
  std::vector<GridCell> cells_;

  Rect area_{};
  Scalar cellsize_{};
  std::size_t columns_{};
  std::size_t rows_{};

  mutable core::SpanHeap<vec2> query_heap_;
};

} // namespace uniform_grid
