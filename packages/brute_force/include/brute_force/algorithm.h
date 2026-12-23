#pragma once

#include <cstddef>
#include <optional>
#include <span>
#include <string_view>
#include <vector>

#include <api/api.h>
#include <core/math/forward/circle.h>
#include <core/math/forward/vec2.h>

#include <brute_force/brute_force.h>

namespace brute_force {

struct BruteForceAlgorithm final : public api::Algorithm {
  ~BruteForceAlgorithm() override;

  std::string_view name() const override;

  void setup(std::span<const core::vec2> points) override;
  void teardown() override;

  std::size_t query(const core::Circle& target, std::span<core::vec2> results) override;

 private:
  std::optional<BruteForce> impl_;
};

} // namespace brute_force
