#pragma once

#include <cstddef>
#include <span>

#include <api/api.h>

namespace brute_force {

[[nodiscard]] std::size_t find_nearest_points(const std::span<const api::vec2> points, const api::Circle& target,
                                              const std::span<api::vec2> output) noexcept;

} // namespace brute_force
