#pragma once

#include <algorithm>
#include <cmath>
#include <optional>

#include <core/math/forward/circle.h>
#include <core/math/forward/rect.h>
#include <core/math/forward/vec2.h>

#include <core/compare.h>
#include <core/math/scalar.h>

namespace core {

// static
inline constexpr Rect Rect::boundingRect(std::span<const vec2> points) noexcept {
  Rect bounds;
  if (!points.empty()) {
    bounds = {points[0].x, points[0].y, points[0].x, points[0].y};
    for (const vec2& p : points.subspan(1)) {
      bounds.expandToInclude(p);
    }
  }
  return bounds;
}

inline constexpr bool Rect::empty() const noexcept {
  return ::core::compare::tolerant_comparator_t::equal_to_v(xmin, xmax)
         && ::core::compare::tolerant_comparator_t::equal_to_v(ymin, ymax);
}
inline constexpr bool Rect::is_normalized() const noexcept { return xmin < xmax && ymin < ymax; }
inline constexpr Rect Rect::normalized() const noexcept {
  return is_normalized() ? (*this)
                         : Rect{std::min(xmin, xmax), std::min(ymin, ymax), std::max(xmin, xmax), std::max(ymin, ymax)};
}
inline constexpr Scalar Rect::width() const noexcept { return xmax - xmin; }
inline constexpr Scalar Rect::height() const noexcept { return ymax - ymin; }
inline constexpr Scalar Rect::cx() const noexcept { return static_cast<Scalar>((xmin + xmax) * constants::HALF); }
inline constexpr Scalar Rect::cy() const noexcept { return static_cast<Scalar>((ymin + ymax) * constants::HALF); }
inline constexpr vec2 Rect::center() const noexcept { return vec2{cx(), cy()}; }
inline constexpr Scalar Rect::area() const noexcept { return width() * height(); }
inline constexpr Scalar Rect::perimeter() const noexcept { return constants::DOUBLE * (width() + height()); }
inline constexpr Scalar Rect::aspect_ratio() const noexcept { return (!empty()) ? width() / height() : 0.0_scalar; }

inline constexpr vec2 Rect::min() const noexcept { return vec2{xmin, ymin}; }
inline constexpr vec2 Rect::max() const noexcept { return vec2{xmax, ymax}; }

inline constexpr vec2 Rect::clamp(vec2 v) const noexcept {
  return vec2{std::clamp(v.x, xmin, xmax), std::clamp(v.y, ymin, ymax)};
}

inline constexpr vec2 Rect::clamp_edge(vec2 v) const noexcept {
  const vec2 p = clamp(v);
  const Scalar near_x = (v.x - xmin < xmax - v.x) ? xmin : xmax;
  const Scalar near_y = (v.y - ymin < ymax - v.y) ? ymin : ymax;
  return (std::abs(p.x - near_x) < std::abs(p.y - near_y)) ? vec2{near_x, p.y} : vec2{p.x, near_y};
}

inline constexpr bool Rect::contains(vec2 v) const noexcept {
  return ::core::compare::intersection_comparator_t::greater_equal_v(v.x, xmin)
         && ::core::compare::intersection_comparator_t::less_equal_v(v.x, xmax)
         && ::core::compare::intersection_comparator_t::greater_equal_v(v.y, ymin)
         && ::core::compare::intersection_comparator_t::less_equal_v(v.y, ymax);
}
inline constexpr bool Rect::intersects(const Rect& rhs) const noexcept {
  return ::core::compare::intersection_comparator_t::less_equal_v(xmin, rhs.xmax)
         && ::core::compare::intersection_comparator_t::greater_equal_v(xmax, rhs.xmin)
         && ::core::compare::intersection_comparator_t::less_equal_v(ymin, rhs.ymax)
         && ::core::compare::intersection_comparator_t::greater_equal_v(ymax, rhs.ymin);
}
inline constexpr bool Rect::intersects(const Circle& circle) const noexcept {
  return ::core::compare::intersection_comparator_t::less_equal_v(clamp(circle.origin).distance_squared(circle.origin),
                                                                  circle.radius_squared());
}

inline constexpr std::optional<Rect> Rect::intersection(const Rect& rhs) const noexcept {
  const Rect result{
    std::max(xmin, rhs.xmin),
    std::max(ymin, rhs.ymin),
    std::min(xmax, rhs.xmax),
    std::min(ymax, rhs.ymax),
  };
  if (!result.is_normalized()) {
    return std::nullopt;
  }
  return result;
}

inline constexpr void Rect::expandToInclude(const vec2& v) noexcept {
  xmin = std::min(xmin, v.x);
  ymin = std::min(ymin, v.y);
  xmax = std::max(xmax, v.x);
  ymax = std::max(ymax, v.y);
}

} // namespace core
