#pragma once

#include <cassert>
#include <concepts>
#include <cstddef>
#include <memory>
#include <type_traits>
#include <utility>

namespace core {

template <typename T>
concept TriviallyDestructible = std::is_trivially_destructible_v<T>;

/// @brief RAII fixed-size uninitialized buffer for trivially destructable types, allocates without constructing items.
template <TriviallyDestructible T>
struct Buffer final {
  constexpr Buffer() noexcept = default;

  constexpr explicit Buffer(std::size_t capacity) noexcept
      : capacity_(capacity)
      , data_(capacity_ ? allocator_.allocate(capacity_) : nullptr) {}

  Buffer(const Buffer&) = delete;
  Buffer& operator=(const Buffer&) = delete;

  constexpr Buffer(Buffer&& other) noexcept { *this = std::move(other); }

  constexpr Buffer& operator=(Buffer&& other) noexcept {
    if (this == &other) {
      return *this;
    }
    release();
    allocator_ = std::move(other.allocator_);
    capacity_ = std::exchange(other.capacity_, 0);
    data_ = std::exchange(other.data_, nullptr);
    return *this;
  }

  ~Buffer() noexcept { release(); }

  [[nodiscard]] constexpr std::size_t capacity() const noexcept { return capacity_; }

  [[nodiscard]] constexpr decltype(auto) operator[](this auto&& self, std::size_t index) noexcept {
    assert(index < self.capacity_);
    return self.data_[index];
  }

  [[nodiscard]] constexpr auto begin(this auto&& self) noexcept { return self.data_; }
  [[nodiscard]] constexpr auto end(this auto&& self) noexcept { return self.data_ + self.capacity_; }

  template <std::integral Index, typename... Args>
    requires std::same_as<Index, std::size_t> || std::same_as<Index, std::ptrdiff_t>
  constexpr void construct_at(Index index, Args&&... args) noexcept {
    assert(index < capacity_);
    std::construct_at(data_ + index, std::forward<Args>(args)...);
  }

 private:
  constexpr void release() noexcept {
    if (!data_) {
      return;
    }
    allocator_.deallocate(data_, capacity_);
    capacity_ = 0;
    data_ = nullptr;
  }

 private:
  std::allocator<T> allocator_;
  std::size_t capacity_ = 0;
  T* data_ = nullptr;
};

} // namespace core
