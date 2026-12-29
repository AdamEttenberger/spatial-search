#pragma once

#include <cstddef>
#include <memory>
#include <optional>
#include <ranges>
#include <span>
#include <string_view>
#include <vector>

#include <core/math/forward/circle.h>
#include <core/math/forward/vec2.h>
#include <core/span_heap.h>
#include <core/spatial_search.h>

namespace api {

/// @brief Interface for an algorithm to find the k-nearest points.
struct Algorithm {
  virtual ~Algorithm() noexcept = default;
  virtual std::string_view name() const noexcept = 0;

  /// @brief Initialize data structures and metadata required to run the query.
  /// @param points
  virtual void setup(std::span<const core::vec2> points) noexcept = 0;

  /// @brief
  virtual void teardown() noexcept = 0;

  /// @brief Collects the nearest vec2 points that intersect the `target`.
  /// This method is thread-safe since it reads immutable information.
  /// @param target The output buffer to fill.
  /// @param output_heap The custom heap to use.
  virtual void query(const core::Circle& target, core::SpanHeap<core::vec2>& output_heap) noexcept = 0;

  /// @brief Collects the nearest vec2 points that intersect the `target`, unordered.
  /// This method is _not_ thread-safe, writes to SpatialSearchBase::query_heap_.
  /// @param target The circular target area to search.
  /// @param output The output buffer to fill.
  /// @return The number of elements found.
  virtual std::size_t query_ordered(const core::Circle& target, std::span<core::vec2> output_span) noexcept = 0;

  /// @brief Collects the nearest vec2 points that intersect the `target`, ordered from nearest to furthest.
  /// This method is _not_ thread-safe, writes to SpatialSearchBase::query_heap_.
  /// @param target The circular target area to search.
  /// @param output The output buffer to fill.
  /// @return The number of elements found.
  virtual std::size_t query_unordered(const core::Circle& target, std::span<core::vec2> output_span) noexcept = 0;
};

template <core::SpatialSearch Impl>
struct SpatialSearchAlgorithm final : public Algorithm {
  SpatialSearchAlgorithm() noexcept = default;

  explicit SpatialSearchAlgorithm(std::span<const core::vec2> points) noexcept
      : impl_(std::in_place, points) {}

  SpatialSearchAlgorithm(const SpatialSearchAlgorithm&) = delete;
  SpatialSearchAlgorithm& operator=(const SpatialSearchAlgorithm&) = delete;
  SpatialSearchAlgorithm(SpatialSearchAlgorithm&&) noexcept = default;
  SpatialSearchAlgorithm& operator=(SpatialSearchAlgorithm&&) noexcept = default;

  ~SpatialSearchAlgorithm() noexcept override = default;

  constexpr std::string_view name() const noexcept override { return Impl::algorithm_name(); }

  void setup(std::span<const core::vec2> points) noexcept override { impl_.emplace(points); }

  void teardown() noexcept override { impl_.reset(); }

  void query(const core::Circle& target, core::SpanHeap<core::vec2>& output_heap) noexcept override {
    return impl_->query(target, output_heap);
  }

  std::size_t query_ordered(const core::Circle& target, std::span<core::vec2> output_span) noexcept override {
    return impl_->query_ordered(target, output_span);
  }

  std::size_t query_unordered(const core::Circle& target, std::span<core::vec2> output_span) noexcept override {
    return impl_->query_unordered(target, output_span);
  }

 private:
  std::optional<Impl> impl_;
};

struct Registry {
  template <core::SpatialSearch Impl>
  void add() noexcept {
    algorithms.emplace_back(std::make_unique<SpatialSearchAlgorithm<Impl>>());
  }

  auto records() const noexcept {
    return algorithms | std::views::transform([](const auto& ptr) -> Algorithm& {
             return *ptr;
           });
  }

 private:
  std::vector<std::unique_ptr<Algorithm>> algorithms;
};

} // namespace api
