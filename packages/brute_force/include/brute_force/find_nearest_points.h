#pragma once

#include <cstddef>
#include <span>

#include <core/math/forward/circle.h>
#include <core/math/forward/vec2.h>

namespace brute_force {

[[nodiscard]] std::size_t find_nearest_points(const std::span<const core::vec2> points, const core::Circle& target,
                                              const std::span<core::vec2> output) noexcept;

} // namespace brute_force
