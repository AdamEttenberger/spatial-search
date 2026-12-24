#pragma once

#include <core/math/forward/rect.h>
#include <core/math/forward/vec2.h>

#include <core/math/scalar.h>

namespace core {

struct vec2;
struct Rect;

struct Circle final {
  vec2 origin{};
  Scalar radius{};

  /// @return true if the radius is zero or negative, (radius <= 0).
  [[nodiscard]] constexpr bool empty() const noexcept;
  /// @return true if the radius is zero or positive, (radius >= 0).
  [[nodiscard]] constexpr bool is_normalized() const noexcept;
  /// @return A new Circle where the radius is zero or positive, (radius >= 0).
  [[nodiscard]] constexpr Circle normalized() const noexcept;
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

static_assert(
  std::is_trivially_copyable_v<Circle>,
  "Circle expected trivially copyable, else verify pass-by-{value|ref} semantics."
);

} // namespace core
