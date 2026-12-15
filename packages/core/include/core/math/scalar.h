#pragma once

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

} // namespace core
