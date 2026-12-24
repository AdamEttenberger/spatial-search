#pragma once

#include <cmath>

#include <core/math/forward/circle.h>
#include <core/math/forward/rect.h>
#include <core/math/forward/vec2.h>

#include <core/compare.h>
#include <core/math/scalar.h>

namespace core {

inline constexpr bool Circle::empty() const noexcept { return radius <= 0.0_scalar; }
inline constexpr bool Circle::is_normalized() const noexcept { return radius >= 0.0_scalar; }
inline constexpr Circle Circle::normalized() const noexcept { return Circle{origin, std::abs(radius)}; }
inline constexpr Scalar Circle::area() const noexcept { return constants::PI * radius_squared(); }
inline constexpr Scalar Circle::circumference() const noexcept { return constants::DOUBLE * constants::PI * radius; }
inline constexpr Scalar Circle::diameter() const noexcept { return radius * constants::DOUBLE; }
inline constexpr Scalar Circle::radius_squared() const noexcept { return radius * radius; }

inline constexpr Rect Circle::bounds() const noexcept {
  return Rect{origin.x - radius, origin.y - radius, origin.x + radius, origin.y + radius};
}
inline constexpr Scalar Circle::distance(vec2 v) const noexcept { return origin.distance(v); }
inline constexpr Scalar Circle::distance_squared(vec2 v) const noexcept { return origin.distance_squared(v); }

inline constexpr vec2 Circle::clamp(vec2 v) const noexcept {
  const vec2 delta = origin - v;
  const auto dist_sq = delta.length_squared();
  if (dist_sq <= radius_squared()) {
    return v;
  }
  return origin + delta * (radius / std::sqrt(dist_sq));
}

inline constexpr vec2 Circle::clamp_edge(vec2 v) const noexcept {
  const vec2 delta = origin - v;
  const auto dist_sq = delta.length_squared();
  if (dist_sq == 0.0_scalar) {
    return vec2{origin.x + radius, origin.y};
  }
  return origin + delta * (radius / std::sqrt(dist_sq));
}

inline constexpr bool Circle::intersects(const Rect& rhs) const noexcept { return rhs.intersects(*this); }
inline constexpr bool Circle::intersects(const Circle& rhs) const noexcept {
  const auto radius_sum = radius + rhs.radius;
  return ::core::compare::intersection_comparator_t::less_equal_v(
    origin.distance_squared(rhs.origin),
    (radius_sum * radius_sum)
  );
}

} // namespace core
