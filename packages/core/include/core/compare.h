#pragma once

#include <cmath>
#include <concepts>
#include <cstdint>
#include <functional>
#include <type_traits>

namespace core::compare {

//
// Helpful constants
//

template <std::floating_point T>
inline constexpr T default_epsilon_v = static_cast<T>(1e-10);

//
// Concepts
//

template <typename T, typename U = T>
concept equal_comparable = requires(const T& a, const U& b) {
  { a == b } -> std::convertible_to<bool>;
};
template <typename T, typename U = T>
concept not_equal_comparable = requires(const T& a, const U& b) {
  { a != b } -> std::convertible_to<bool>;
};
template <typename T, typename U = T>
concept less_comparable = requires(const T& a, const U& b) {
  { a < b } -> std::convertible_to<bool>;
};
template <typename T, typename U = T>
concept less_equal_comparable = requires(const T& a, const U& b) {
  { a <= b } -> std::convertible_to<bool>;
};
template <typename T, typename U = T>
concept greater_comparable = requires(const T& a, const U& b) {
  { a > b } -> std::convertible_to<bool>;
};
template <typename T, typename U = T>
concept greater_equal_comparable = requires(const T& a, const U& b) {
  { a >= b } -> std::convertible_to<bool>;
};

//
// Generic comparators
//

using equal_to = std::ranges::equal_to;

using not_equal_to = std::ranges::not_equal_to;

using less = std::ranges::less;

using less_equal = std::ranges::less_equal;

using greater = std::ranges::greater;

using greater_equal = std::ranges::greater_equal;

//
// Approximate comparators
//

struct approximate_equal_to final {
  double epsilon = default_epsilon_v<double>;
  template <std::floating_point T>
  [[nodiscard]] constexpr bool operator()(T a, T b) const noexcept {
    return std::abs(a - b) <= static_cast<T>(epsilon);
  }
  template <typename T>
    requires(!std::floating_point<T> && equal_comparable<T>)
  [[nodiscard]] constexpr bool operator()(const T& a, const T& b) const noexcept {
    return a == b;
  }
};

struct approximate_not_equal_to final {
  double epsilon = default_epsilon_v<double>;
  template <std::floating_point T>
  [[nodiscard]] constexpr bool operator()(T a, T b) const noexcept {
    const auto diff = std::abs(a - b);
    if (std::isnan(diff)) {
      return true;
    }
    return diff > static_cast<T>(epsilon);
  }
  template <typename T>
    requires(!std::floating_point<T> && not_equal_comparable<T>)
  [[nodiscard]] constexpr bool operator()(const T& a, const T& b) const noexcept {
    return a != b;
  }
};

struct approximate_less final {
  double epsilon = default_epsilon_v<double>;
  template <std::floating_point T>
  [[nodiscard]] constexpr bool operator()(T a, T b) const noexcept {
    return (b - a) > static_cast<T>(epsilon);
  }
  template <typename T>
    requires(!std::floating_point<T> && less_comparable<T>)
  [[nodiscard]] constexpr bool operator()(const T& a, const T& b) const noexcept {
    return a < b;
  }
};

struct approximate_less_equal final {
  double epsilon = default_epsilon_v<double>;
  template <std::floating_point T>
  [[nodiscard]] constexpr bool operator()(T a, T b) const noexcept {
    return (a - b) <= static_cast<T>(epsilon);
  }
  template <typename T>
    requires(!std::floating_point<T> && less_equal_comparable<T>)
  [[nodiscard]] constexpr bool operator()(const T& a, const T& b) const noexcept {
    return a <= b;
  }
};

struct approximate_greater final {
  double epsilon = default_epsilon_v<double>;
  template <std::floating_point T>
  [[nodiscard]] constexpr bool operator()(T a, T b) const noexcept {
    return (a - b) > static_cast<T>(epsilon);
  }
  template <typename T>
    requires(!std::floating_point<T> && greater_comparable<T>)
  [[nodiscard]] constexpr bool operator()(const T& a, const T& b) const noexcept {
    return a > b;
  }
};

struct approximate_greater_equal final {
  double epsilon = default_epsilon_v<double>;
  template <std::floating_point T>
  [[nodiscard]] constexpr bool operator()(T a, T b) const noexcept {
    return (b - a) <= static_cast<T>(epsilon);
  }
  template <typename T>
    requires(!std::floating_point<T> && greater_equal_comparable<T>)
  [[nodiscard]] constexpr bool operator()(const T& a, const T& b) const noexcept {
    return a >= b;
  }
};

//
// Utility definitions
//

enum class ComparisonMode : uint8_t {
  Strict,
  Tolerant,
};

template <ComparisonMode Mode>
struct Comparator;

template <>
struct Comparator<ComparisonMode::Strict> final {
  using equal_to_t = ::core::compare::equal_to;
  using not_equal_to_t = ::core::compare::not_equal_to;
  using less_t = ::core::compare::less;
  using less_equal_t = ::core::compare::less_equal;
  using greater_t = ::core::compare::greater;
  using greater_equal_t = ::core::compare::greater_equal;
  static constexpr equal_to_t equal_to_v{};
  static constexpr not_equal_to_t not_equal_to_v{};
  static constexpr less_t less_v{};
  static constexpr less_equal_t less_equal_v{};
  static constexpr greater_t greater_v{};
  static constexpr greater_equal_t greater_equal_v{};
};

template <>
struct Comparator<ComparisonMode::Tolerant> final {
  using equal_to_t = ::core::compare::approximate_equal_to;
  using not_equal_to_t = ::core::compare::approximate_not_equal_to;
  using less_t = ::core::compare::approximate_less;
  using less_equal_t = ::core::compare::approximate_less_equal;
  using greater_t = ::core::compare::approximate_greater;
  using greater_equal_t = ::core::compare::approximate_greater_equal;
  static constexpr equal_to_t equal_to_v{};
  static constexpr not_equal_to_t not_equal_to_v{};
  static constexpr less_t less_v{};
  static constexpr less_equal_t less_equal_v{};
  static constexpr greater_t greater_v{};
  static constexpr greater_equal_t greater_equal_v{};
};

using default_comparator_t = Comparator<ComparisonMode::Strict>;
using tolerant_comparator_t = Comparator<ComparisonMode::Tolerant>;
using intersection_comparator_t = tolerant_comparator_t;

} // namespace core::compare
