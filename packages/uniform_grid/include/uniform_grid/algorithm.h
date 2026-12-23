#pragma once

#include <cstddef>
#include <span>
#include <string_view>

#include <api/api.h>
#include <core/math/forward/circle.h>
#include <core/math/forward/vec2.h>

#include <uniform_grid/grid.h>

namespace uniform_grid {

struct UniformGridAlgorithm final : public api::Algorithm {
  ~UniformGridAlgorithm() override;

  std::string_view name() const override;

  void setup(std::span<const core::vec2> points) override;
  void teardown() override;

  std::size_t query(const core::Circle& target, std::span<core::vec2> results) override;

 private:
  std::optional<Grid> impl_;
};

} // namespace uniform_grid
