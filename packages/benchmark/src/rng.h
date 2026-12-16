#pragma once

#include <cstddef>
#include <random>

#include <core/math.h>

namespace algorithm_benchmark {

struct RNG final {
  [[nodiscard]] vec2 position() noexcept {
    static std::uniform_real_distribution<Scalar> dist_position(-1000.0, 1000.0);
    return vec2{dist_position(rng_), dist_position(rng_)};
  }

  [[nodiscard]] Circle circle() noexcept {
    static std::uniform_real_distribution<Scalar> dist_radius(0.0, 200.0);
    return Circle{
      .origin = position(),
      .radius = dist_radius(rng_),
    };
  }

  [[nodiscard]] std::size_t query_limit() noexcept {
    static std::uniform_int_distribution<std::size_t> dist_index(0uz, 100uz);
    return dist_index(rng_);
  }

 private:
  std::mt19937 rng_ = std::mt19937(1337);
};

} // namespace algorithm_benchmark
