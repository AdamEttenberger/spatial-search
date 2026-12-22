#pragma once

#include <algorithm>
#include <array>
#include <concepts>
#include <cstdint>
#include <ranges>
#include <span>
#include <vector>

#include <core/math.h>

namespace core {

template <typename T>
using DefaultSpanHeapComparer = std::conditional_t<FloatingPoint<T>, approx_comparer::less, std::ranges::less>;

template <typename T, typename P = Scalar, typename Comp = DefaultSpanHeapComparer<P>>
  requires std::strict_weak_order<Comp, P, P>
struct SpanHeap final {
  explicit SpanHeap(std::span<T> values) noexcept
      : values_(values) {
    priorities_.reserve(values.size());
  }

  [[nodiscard]] std::size_t size() const noexcept { return priorities_.size(); }
  [[nodiscard]] std::size_t capacity() const noexcept { return values_.size(); }
  [[nodiscard]] bool full() const noexcept { return capacity() == size(); }
  /// @brief Only valid when `size() > 0`, returns the top priority element from the heap
  [[nodiscard]] P top_priority() const noexcept { return priorities_.front().priority; }

  [[nodiscard]] bool should_prune_group(P min_priority) const noexcept {
    return !capacity() || (full() && !Comp{}(min_priority, top_priority()));
  }

  void add(T value, P priority) noexcept {
    if (!capacity()) {
      return;
    }
    if (size() < capacity()) {
      const uint32_t slot = static_cast<uint32_t>(size());
      values_[slot] = std::move(value);
      priorities_.emplace_back(priority, slot);
    } else {
      if (!Comp{}(priority, top_priority())) {
        return;
      }
      std::ranges::pop_heap(priorities_, Comp{}, &Node::priority);
      Node& evicted_node = priorities_.back();
      values_[evicted_node.slot] = std::move(value);
      evicted_node.priority = priority;
    }
    std::ranges::push_heap(priorities_, Comp{}, &Node::priority);
  }

 private:
  struct Node final {
    P priority;
    uint32_t slot;
  };
  std::span<T> values_;
  std::vector<Node> priorities_;
};

} // namespace core
