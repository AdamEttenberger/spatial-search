#pragma once

#include <cmath>
#include <concepts>
#include <numbers>
#include <type_traits>

namespace core {

template <typename T>
concept FloatingPoint = std::floating_point<T>;

using Scalar = std::conditional_t<USE_DOUBLE_PRECISION == 1, double, float>;

constexpr Scalar operator""_scalar(long double value) noexcept { return static_cast<Scalar>(value); }

namespace constants {

constexpr Scalar HALF = 0.5_scalar;
constexpr Scalar DOUBLE = 2.0_scalar;
constexpr Scalar PI = std::numbers::pi_v<Scalar>;
constexpr Scalar TAU = PI * 2.0_scalar;

} // namespace constants

template <FloatingPoint T>
constexpr bool approx_equal(T a, T b, T epsilon = 1e-10) {
  return !std::isnan(a) && !std::isnan(b) && std::abs(a - b) <= epsilon;
}

template <FloatingPoint T>
constexpr bool approx_less(T a, T b, T epsilon = 1e-10) {
  return !std::isnan(a) && !std::isnan(b) && (b - a) > epsilon;
}

template <FloatingPoint T>
constexpr bool approx_less_equal(T a, T b, T epsilon = 1e-10) {
  return !std::isnan(a) && !std::isnan(b) && (a - b) <= epsilon;
}

template <FloatingPoint T>
constexpr bool approx_greater(T a, T b, T epsilon = 1e-10) {
  return !std::isnan(a) && !std::isnan(b) && (a - b) > epsilon;
}

template <FloatingPoint T>
constexpr bool approx_greater_equal(T a, T b, T epsilon = 1e-10) {
  return !std::isnan(a) && !std::isnan(b) && (b - a) <= epsilon;
}

namespace approx_comparer {

struct equal final {
  template <FloatingPoint T>
  [[nodiscard]] constexpr bool operator()(T a, T b) const noexcept {
    return approx_equal(a, b);
  }
};
struct less final {
  template <FloatingPoint T>
  [[nodiscard]] constexpr bool operator()(T a, T b) const noexcept {
    return approx_less(a, b);
  }
};
struct less_equal final {
  template <FloatingPoint T>
  [[nodiscard]] constexpr bool operator()(T a, T b) const noexcept {
    return approx_less_equal(a, b);
  }
};
struct greater final {
  template <FloatingPoint T>
  [[nodiscard]] constexpr bool operator()(T a, T b) const noexcept {
    return approx_greater(a, b);
  }
};
struct greater_equal final {
  template <FloatingPoint T>
  [[nodiscard]] constexpr bool operator()(T a, T b) const noexcept {
    return approx_greater_equal(a, b);
  }
};

} // namespace approx_comparer

} // namespace core
