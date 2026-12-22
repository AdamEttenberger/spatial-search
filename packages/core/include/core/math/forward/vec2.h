#pragma once

#include <cstddef>
#include <initializer_list>

#include <core/math/scalar.h>

namespace core {

struct vec2 final {
  Scalar x{};
  Scalar y{};

  template <typename T>
    requires std::is_arithmetic_v<T>
  static constexpr vec2 make(T x, T y) noexcept;

  template <typename T>
    requires std::is_arithmetic_v<T>
  static constexpr vec2 make(std::initializer_list<T> values) noexcept;

  [[nodiscard]] constexpr bool operator==(const vec2&) const noexcept;

  [[nodiscard]] constexpr decltype(auto) operator[](this auto&& self, std::size_t index) noexcept;

  [[nodiscard]] constexpr vec2 operator+(const vec2& rhs) const noexcept;
  [[nodiscard]] constexpr vec2 operator-(const vec2& rhs) const noexcept;
  [[nodiscard]] constexpr vec2 operator*(const vec2& rhs) const noexcept;
  [[nodiscard]] constexpr vec2 operator/(const vec2& rhs) const noexcept;
  [[nodiscard]] constexpr vec2 operator*(Scalar scalar) const noexcept;
  [[nodiscard]] constexpr vec2 operator/(Scalar scalar) const noexcept;

  [[nodiscard]] constexpr vec2 operator-() const noexcept;

  [[nodiscard]] constexpr vec2& operator+=(const vec2& rhs) noexcept;
  [[nodiscard]] constexpr vec2& operator-=(const vec2& rhs) noexcept;
  [[nodiscard]] constexpr vec2& operator*=(const vec2& rhs) noexcept;
  [[nodiscard]] constexpr vec2& operator/=(const vec2& rhs) noexcept;
  [[nodiscard]] constexpr vec2& operator*=(Scalar scalar) noexcept;
  [[nodiscard]] constexpr vec2& operator/=(Scalar scalar) noexcept;

  [[nodiscard]] constexpr Scalar length() const noexcept;
  [[nodiscard]] constexpr Scalar length_squared() const noexcept;
  [[nodiscard]] constexpr Scalar distance(const vec2& rhs) const noexcept;
  [[nodiscard]] constexpr Scalar distance_squared(const vec2& rhs) const noexcept;
  [[nodiscard]] constexpr vec2 normalized() const noexcept;
  [[nodiscard]] constexpr Scalar dot(const vec2& rhs) const noexcept;
  [[nodiscard]] constexpr Scalar cross(const vec2& rhs) const noexcept;
};

//
// Helpers
//

[[nodiscard]] inline constexpr vec2 operator*(Scalar scalar, const vec2& v) noexcept { return v * scalar; }

static_assert(std::is_trivially_copyable_v<vec2>,
              "vec2 expected trivially copyable, else verify pass-by-{value|ref} semantics.");

} // namespace core
