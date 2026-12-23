#pragma once

#include <cstddef>
#include <span>
#include <string_view>

#include <api/api.h>
#include <core/math/forward/circle.h>
#include <core/math/forward/vec2.h>

#include <kd_tree/kd_tree.h>

namespace kd_tree {

struct FlatKDTreeAlgorithm final : public api::Algorithm {
  ~FlatKDTreeAlgorithm() override;

  std::string_view name() const override;

  void setup(std::span<const core::vec2> points) override;
  void teardown() override;

  std::size_t query(const core::Circle& target, std::span<core::vec2> results) override;

 private:
  std::optional<FlatKDTree> impl_;
};

} // namespace kd_tree
