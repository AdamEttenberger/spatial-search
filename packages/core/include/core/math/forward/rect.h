#pragma once

#include <optional>

#include <core/math/forward/circle.h>
#include <core/math/forward/vec2.h>

#include <core/math/scalar.h>

namespace core {

struct vec2;
struct Circle;

struct Rect final {
  Scalar xmin{};
  Scalar ymin{};
  Scalar xmax{};
  Scalar ymax{};

  [[nodiscard]] static constexpr Rect boundingRect(std::span<const vec2> points) noexcept;

  /// @return true if either extent is zero or negative, (min >= max).
  [[nodiscard]] constexpr bool empty() const noexcept;
  /// @return true if either extent is zero or positive, (min <= max).
  [[nodiscard]] constexpr bool is_normalized() const noexcept;
  /// @return A new Rect where both extents are zero or positive, (min <= max).
  [[nodiscard]] constexpr Rect normalized() const noexcept;
  /// @return The horizontal extent, may be negative.
  [[nodiscard]] constexpr Scalar width() const noexcept;
  /// @return The vertical extent, may be negative.
  [[nodiscard]] constexpr Scalar height() const noexcept;
  /// @return The midpoint of the horizontal extent.
  [[nodiscard]] constexpr Scalar cx() const noexcept;
  /// @return The midpoint of the vertical extent.
  [[nodiscard]] constexpr Scalar cy() const noexcept;
  /// @return A new vec2 at the center of both extents.
  [[nodiscard]] constexpr vec2 center() const noexcept;
  [[nodiscard]] constexpr Scalar area() const noexcept;
  [[nodiscard]] constexpr Scalar perimeter() const noexcept;
  [[nodiscard]] constexpr Scalar aspect_ratio() const noexcept;

  /// @return The lower bound, vec2{xmin, ymin}
  [[nodiscard]] constexpr vec2 min() const noexcept;
  /// @return The upper bound, vec2{xmax, ymax}
  [[nodiscard]] constexpr vec2 max() const noexcept;
  /// @return The closest point to the rectangle, may be contained by the rectangle.
  [[nodiscard]] constexpr vec2 clamp(vec2 v) const noexcept;
  /// @return The closest point to the edge of the rectangle.
  [[nodiscard]] constexpr vec2 clamp_edge(vec2 v) const noexcept;

  [[nodiscard]] constexpr bool contains(vec2 v) const noexcept;
  [[nodiscard]] constexpr bool intersects(const Rect& rhs) const noexcept;
  [[nodiscard]] constexpr bool intersects(const Circle& circle) const noexcept;

  /// @return The overlapping area if (!empty()), otherwise std::nullopt.
  [[nodiscard]] constexpr std::optional<Rect> intersection(const Rect& rhs) const noexcept;

  constexpr void expandToInclude(const vec2& v) noexcept;
};

static_assert(
  std::is_trivially_copyable_v<Rect>,
  "Rect expected trivially copyable, else verify pass-by-{value|ref} semantics."
);

} // namespace core
