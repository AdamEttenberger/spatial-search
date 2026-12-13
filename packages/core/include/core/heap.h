#pragma once

#include <algorithm>
#include <cstddef>
#include <functional>
#include <iterator>
#include <new>
#include <optional>
#include <ranges>
#include <utility>
#include <vector>

#include <api/scalar.h>

#ifdef _MSC_VER
#pragma warning(push)
#pragma warning(disable : 4324)
#endif

namespace core {

template <typename T, typename Comp = std::ranges::less>
struct alignas(std::hardware_destructive_interference_size) Heap final {
  Heap() = default;

  explicit Heap(std::optional<std::size_t> maybe_capacity)
      : capacity(maybe_capacity) {
    if (capacity.value()) {
      nodes.reserve(capacity.value());
    }
  }

  explicit Heap(std::size_t new_capacity)
      : Heap(std::optional(new_capacity)) {}

  [[nodiscard]] std::size_t size() const { return nodes.size(); }
  [[nodiscard]] bool full() const { return capacity.has_value() && capacity.value() == size(); }
  [[nodiscard]] std::optional<api::Scalar> top_priority() const {
    return nodes.empty() ? std::nullopt : std::optional(nodes.front().priority);
  }
  [[nodiscard]] auto values() const { return nodes | std::views::transform(&Node::value); }

  void add(T value, api::Scalar priority) {
    if (!capacity.has_value() || size() < capacity.value()) {
      nodes.emplace_back(std::move(value), priority);
    } else {
      if (!capacity.value() || nodes.empty() || !Comp{}(priority, nodes.front().priority)) {
        return;
      }
      std::ranges::pop_heap(nodes, Comp{}, &Node::priority);
      nodes.back() = {std::move(value), priority};
    }
    std::ranges::push_heap(nodes, Comp{}, &Node::priority);
  }

  std::size_t copy(const std::span<T> output) {
    const auto [_, output_end] = std::ranges::copy(values() | std::views::take(output.size()), output.begin());
    return static_cast<std::size_t>(std::ranges::distance(output.begin(), output_end));
  }

 private:
  struct Node {
    T value;
    api::Scalar priority;
  };
  std::optional<std::size_t> capacity;
  std::vector<Node> nodes;
};

} // namespace core

#ifdef _MSC_VER
#pragma warning(pop)
#endif
