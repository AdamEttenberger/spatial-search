#pragma once

#include <api/forward/rect.h>
#include <api/forward/vec2.h>

#include <api/scalar.h>

namespace api {

struct vec2;
struct Rect;

struct Circle final {
  vec2 origin;
  Scalar radius;

  [[nodiscard]] constexpr Scalar area() const noexcept;
  [[nodiscard]] constexpr Scalar circumference() const noexcept;
  [[nodiscard]] constexpr Scalar diameter() const noexcept;
  [[nodiscard]] constexpr Scalar radius_squared() const noexcept;

  [[nodiscard]] constexpr Rect bounds() const noexcept;
  [[nodiscard]] constexpr Scalar distance(vec2 v) const noexcept;
  [[nodiscard]] constexpr Scalar distance_squared(vec2 v) const noexcept;

  /// @return The closest point to the circle, may be contained by the circle.
  [[nodiscard]] constexpr vec2 clamp(vec2 v) const noexcept;

  /// @return The closest point to the edge of the circle.
  [[nodiscard]] constexpr vec2 clamp_edge(vec2 v) const noexcept;

  [[nodiscard]] constexpr bool intersects(const Rect& rhs) const noexcept;
  [[nodiscard]] constexpr bool intersects(const Circle& rhs) const noexcept;
};

} // namespace api
