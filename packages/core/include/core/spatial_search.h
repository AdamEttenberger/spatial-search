#pragma once

#include <concepts>
#include <cstddef>
#include <functional>
#include <span>
#include <string_view>
#include <type_traits>
#include <utility>

#include <core/math/forward/circle.h>
#include <core/math/forward/vec2.h>
#include <core/span_heap.h>
#include <core/util.h>

namespace core {

template <typename T>
concept SpatialSearch = requires(T& t, std::span<const core::vec2> points, const core::Circle& target,
                                 core::SpanHeap<core::vec2>& output_heap, std::span<core::vec2> output_span) {
  { std::constructible_from<T, decltype((points))> };
  { std::is_destructible_v<T> };
  { !std::is_array_v<T> };
  { t.name() } -> std::convertible_to<std::string_view>;
  { t.query(target, output_heap) } -> std::same_as<void>;
  { t.query_ordered(target, output_span) } -> std::same_as<std::size_t>;
  { t.query_unordered(target, output_span) } -> std::same_as<std::size_t>;
};

namespace detail {

/// @brief Grants access to a protected query_impl without any friend declarations
template <typename T>
  requires std::same_as<T, std::remove_cvref_t<T>>
struct SpatialSearchImplProbe : T {
  static decltype(auto) call_algorithm_name() noexcept { return SpatialSearchImplProbe::algorithm_name(); }

  template <typename Self>
  static decltype(auto) call_query_impl(Self&& self, const core::Circle& target,
                                        core::SpanHeap<core::vec2>& output_heap) noexcept {
    return std::invoke(&SpatialSearchImplProbe::query_impl, std::forward<Self>(self), target, output_heap);
  }

  template <typename Self>
  static constexpr bool has_interface = requires(Self&& self, std::span<const core::vec2> points,
                                                 const core::Circle& target, core::SpanHeap<core::vec2>& output_heap) {
    { std::constructible_from<Self, decltype((points))> };
    { SpatialSearchImplProbe::algorithm_name() } -> std::convertible_to<std::string_view>;
    {
      std::invoke(&SpatialSearchImplProbe::query_impl, std::forward<Self>(self), target, output_heap)
    } -> std::same_as<void>;
  };
};

} // namespace detail

template <typename T>
using SpatialSearchImplProbe = detail::SpatialSearchImplProbe<std::remove_cvref_t<T>>;

template <typename Self>
concept SpatialSearchImpl = SpatialSearchImplProbe<Self>::template has_interface<Self>;

struct SpatialSearchBase {
 public:
  SpatialSearchBase() noexcept = default;
  SpatialSearchBase(const SpatialSearchBase&) = delete;
  SpatialSearchBase& operator=(const SpatialSearchBase&) = delete;
  SpatialSearchBase(SpatialSearchBase&&) noexcept = default;
  SpatialSearchBase& operator=(SpatialSearchBase&&) noexcept = default;
  virtual ~SpatialSearchBase() noexcept = default;

  template <SpatialSearchImpl Self>
  [[nodiscard]] constexpr std::string_view name(this Self&&) noexcept {
    return SpatialSearchImplProbe<Self>::call_algorithm_name();
  }

  /// @brief Collects the nearest vec2 points that intersect the `target`.
  /// @param target The output buffer to fill.
  /// @param output_heap The custom heap to use.
  template <SpatialSearchImpl Self>
  void query(this Self&& self, const core::Circle& target, core::SpanHeap<core::vec2>& output_heap) noexcept {
    output_heap.clear();
    SpatialSearchImplProbe<Self>::call_query_impl(std::forward<Self>(self), target, output_heap);
  }

  /// @brief Collects the nearest vec2 points that intersect the `target`, unordered.
  /// @param target The circular target area to search.
  /// @param output The output buffer to fill.
  /// @return The number of elements found.
  template <SpatialSearchImpl Self>
  [[nodiscard]] std::size_t query_ordered(this Self&& self, const core::Circle& target,
                                          std::span<core::vec2> output) noexcept {
    self.query_heap_.reset(output);
    SpatialSearchImplProbe<Self>::call_query_impl(std::forward<Self>(self), target, self.query_heap_);
    return self.query_heap_.sort_and_release();
  }

  /// @brief Collects the nearest vec2 points that intersect the `target`, ordered from nearest to furthest.
  /// @param target The circular target area to search.
  /// @param output The output buffer to fill.
  /// @return The number of elements found.
  template <SpatialSearchImpl Self>
  [[nodiscard]] std::size_t query_unordered(this Self&& self, const core::Circle& target,
                                            std::span<core::vec2> output) noexcept {
    self.query_heap_.reset(output);
    SpatialSearchImplProbe<Self>::call_query_impl(std::forward<Self>(self), target, self.query_heap_);
    return self.query_heap_.release();
  }

 private:
  mutable core::SpanHeap<core::vec2> query_heap_;
};

} // namespace core
