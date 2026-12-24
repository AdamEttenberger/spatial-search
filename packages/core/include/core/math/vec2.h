#pragma once

#include <cassert>
#include <cmath>
#include <cstddef>

#include <core/math/forward/vec2.h>

#include <core/check.h>
#include <core/math/scalar.h>

namespace core {

template <typename T>
  requires std::is_arithmetic_v<T>
constexpr vec2 vec2::make(T x, T y) noexcept {
  return vec2{static_cast<Scalar>(x), static_cast<Scalar>(y)};
}

template <typename T>
  requires std::is_arithmetic_v<T>
constexpr vec2 vec2::make(std::initializer_list<T> values) noexcept {
  return vec2{static_cast<Scalar>(values.begin()[0]), static_cast<Scalar>(values.begin()[1])};
}

inline constexpr decltype(auto) vec2::operator[](this auto&& self, std::size_t index) noexcept {
  CHECK(index < 2);
  static constexpr Scalar vec2::* data[] = {&vec2::x, &vec2::y};
  return self.*data[index];
};

inline constexpr bool vec2::operator==(const vec2&) const noexcept = default;

inline constexpr vec2 vec2::operator+(const vec2& rhs) const noexcept { return vec2{x + rhs.x, y + rhs.y}; }
inline constexpr vec2 vec2::operator-(const vec2& rhs) const noexcept { return vec2{x - rhs.x, y - rhs.y}; }
inline constexpr vec2 vec2::operator*(const vec2& rhs) const noexcept { return vec2{x * rhs.x, y * rhs.y}; }
inline constexpr vec2 vec2::operator/(const vec2& rhs) const noexcept { return vec2{x / rhs.x, y / rhs.y}; }
inline constexpr vec2 vec2::operator*(Scalar scalar) const noexcept { return vec2{x * scalar, y * scalar}; }
inline constexpr vec2 vec2::operator/(Scalar scalar) const noexcept { return vec2{x / scalar, y / scalar}; }

inline constexpr vec2 vec2::operator-() const noexcept { return vec2{-x, -y}; }

inline constexpr vec2& vec2::operator+=(const vec2& rhs) noexcept {
  x += rhs.x;
  y += rhs.y;
  return *this;
}
inline constexpr vec2& vec2::operator-=(const vec2& rhs) noexcept {
  x -= rhs.x;
  y -= rhs.y;
  return *this;
}
inline constexpr vec2& vec2::operator*=(const vec2& rhs) noexcept {
  x *= rhs.x;
  y *= rhs.y;
  return *this;
}
inline constexpr vec2& vec2::operator/=(const vec2& rhs) noexcept {
  x /= rhs.x;
  y /= rhs.y;
  return *this;
}
inline constexpr vec2& vec2::operator*=(Scalar scalar) noexcept {
  x *= scalar;
  y *= scalar;
  return *this;
}
inline constexpr vec2& vec2::operator/=(Scalar scalar) noexcept {
  x /= scalar;
  y /= scalar;
  return *this;
}

inline constexpr Scalar vec2::length() const noexcept { return std::sqrt(length_squared()); }
inline constexpr Scalar vec2::length_squared() const noexcept { return (x * x) + (y * y); }
inline constexpr Scalar vec2::distance(const vec2& rhs) const noexcept { return std::sqrt(distance_squared(rhs)); }
inline constexpr Scalar vec2::distance_squared(const vec2& rhs) const noexcept {
  return operator-(rhs).length_squared();
}
inline constexpr vec2 vec2::normalized() const noexcept {
  return (x != 0.0_scalar || y != 0.0_scalar) ? *this / length() : *this;
}
inline constexpr Scalar vec2::dot(const vec2& rhs) const noexcept { return (x * rhs.x) + (y * rhs.y); }
inline constexpr Scalar vec2::cross(const vec2& rhs) const noexcept { return (x * rhs.y) - (y * rhs.x); }

} // namespace core
