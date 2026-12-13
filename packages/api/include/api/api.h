#pragma once

#include <cstddef>
#include <generator>
#include <memory>
#include <ranges>
#include <span>
#include <string_view>
#include <vector>

#include <api/circle.h>
#include <api/rect.h>
#include <api/scalar.h>
#include <api/vec2.h>

namespace api {

/// @brief Interface for an algorithm to find the k-nearest points.
struct Algorithm {
  virtual ~Algorithm() = default;
  virtual std::string_view name() const = 0;

  /// @brief Initialize data structures and metadata required to run the query.
  /// @param points
  virtual void setup(const std::span<const vec2> points) = 0;

  /// @brief
  virtual void teardown() = 0;

  /// @brief Query to find the k-nearest points.
  /// @param target The circular target area to search.
  /// @param results The output buffer to fill.
  /// @return The number of elements found.
  virtual std::size_t query(const Circle& target, const std::span<vec2> results) = 0;
};

struct Registry {
  template <typename T>
  void add() noexcept {
    algorithms.emplace_back(std::make_unique<T>());
  }

  auto records() const {
    return algorithms | std::views::transform([](const auto& ptr) -> Algorithm& {
             return *ptr;
           });
  }

 private:
  std::vector<std::unique_ptr<Algorithm>> algorithms;
};

} // namespace api
