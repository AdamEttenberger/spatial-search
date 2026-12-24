#pragma once

#include <cstdio>
#include <cstdlib>
#include <source_location>
#include <string_view>

namespace core {

[[noreturn]] inline void check_failed(std::string_view expression, std::string_view message = {}) noexcept {
  std::fprintf(
    stderr,
    "CHECK failed: %.*s%s%.*s\n",
    static_cast<int>(expression.size()),
    expression.data(),
    message.empty() ? "" : " - ",
    static_cast<int>(message.size()),
    message.data()
  );

  std::fflush(stderr);
  std::abort();
}

} // namespace core

#define CHECK(expr, ...) ((expr) ? static_cast<void>(0) : ::core::check_failed(#expr __VA_OPT__(, ) __VA_ARGS__))
