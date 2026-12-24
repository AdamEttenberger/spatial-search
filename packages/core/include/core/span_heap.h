#pragma once

#include <algorithm>
#include <array>
#include <cassert>
#include <concepts>
#include <cstddef>
#include <cstdint>
#include <ranges>
#include <span>
#include <utility>
#include <vector>

#include <core/math.h>

namespace core {

template <typename T>
using DefaultIntersectionComp = std::conditional_t<std::floating_point<T>, approx_comparer::less, std::ranges::less>;

template <typename T, typename P = Scalar, typename OrderComp = std::ranges::less,
          typename IntersectionComp = DefaultIntersectionComp<P>>
struct SpanHeap final {
  SpanHeap() noexcept = default;

  explicit SpanHeap(std::span<T> output) noexcept { reset(output); }

  SpanHeap(const SpanHeap&) = delete;
  SpanHeap& operator=(const SpanHeap&) = delete;
  SpanHeap(SpanHeap&& other) noexcept { operator=(std::move(other)); }
  SpanHeap& operator=(SpanHeap&& other) noexcept {
    values_ = std::exchange(other.values_, {});
    priorities_ = std::exchange(other.priorities_, {});
    return *this;
  }

  ~SpanHeap() noexcept {
    assert(!capacity());
    if (!capacity()) {
      return;
    }
    static_cast<void>(release());
  }

  [[nodiscard]] std::size_t size() const noexcept { return priorities_.size(); }
  [[nodiscard]] std::size_t capacity() const noexcept { return values_.size(); }
  [[nodiscard]] bool full() const noexcept { return capacity() == size(); }
  /// @brief Only valid when `size() > 0`, returns the top priority element from the heap
  [[nodiscard]] P top_priority() const noexcept { return priorities_.front().priority; }

  [[nodiscard]] bool should_prune_group(P min_priority) const noexcept {
    return !capacity() || (full() && !IntersectionComp{}(min_priority, top_priority()));
  }

  void reset(std::span<T> output = {}) {
    values_ = std::move(output);
    priorities_.clear();
    priorities_.reserve(values_.size());
  }

  void clear() { priorities_.clear(); }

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
      std::ranges::pop_heap(priorities_, OrderComp{}, &Node::priority);
      Node& evicted_node = priorities_.back();
      values_[evicted_node.slot] = std::move(value);
      evicted_node.priority = priority;
    }
    std::ranges::push_heap(priorities_, OrderComp{}, &Node::priority);
  }

  [[nodiscard]] std::size_t release() noexcept {
    const std::size_t count = size();
    reset();
    return count;
  }

  [[nodiscard]] std::size_t sort_and_release() noexcept {
    std::ranges::sort(priorities_, OrderComp{}, &Node::priority);
    for (uint32_t index = 0; index < static_cast<uint32_t>(size()); ++index) {
      uint32_t current = index;
      while (priorities_[current].slot != index) {
        const uint32_t next = priorities_[current].slot;
        std::ranges::swap(values_[current], values_[next]);
        priorities_[current].slot = current;
        current = next;
      }
      priorities_[current].slot = current;
    }
    return release();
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
