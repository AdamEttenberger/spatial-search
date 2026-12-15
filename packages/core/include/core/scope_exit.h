#pragma once

#include <concepts>
#include <functional>
#include <optional>
#include <utility>

namespace core {

template <typename Func>
concept Callback = std::is_nothrow_move_constructible_v<Func>
                   && std::is_copy_constructible_v<Func>
                   && std::same_as<std::invoke_result_t<Func&>, void>;

template <Callback Func>
struct scope_exit final {
  explicit scope_exit(Func callback) noexcept
      : callback_(std::move(callback)) {}

  scope_exit(const scope_exit&) = delete;
  scope_exit& operator=(const scope_exit&) = delete;
  scope_exit(scope_exit&&) = delete;
  scope_exit& operator=(scope_exit&&) = delete;

  ~scope_exit() noexcept {
    if (!callback_.has_value()) {
      return;
    }
    std::invoke(callback_.value());
    release();
  }

  void release() noexcept { callback_.reset(); }

 private:
  std::optional<Func> callback_;
};

template <Callback Func>
scope_exit(Func) -> scope_exit<Func>;

} // namespace core
