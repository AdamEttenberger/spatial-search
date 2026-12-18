#pragma once

#include <cstddef>
#include <span>
#include <string_view>

#include <api/api.h>
#include <core/math/forward/circle.h>
#include <core/math/forward/vec2.h>

#include <quad_tree/quad_tree.h>

namespace quad_tree {

struct FlatQuadTreeAlgorithm final : public api::Algorithm {
  ~FlatQuadTreeAlgorithm() override;

  std::string_view name() const override;

  void setup(std::span<const core::vec2> points) override;
  void teardown() override;

  std::size_t query(const core::Circle& target, std::span<core::vec2> results) override;

 private:
  std::optional<FlatQuadTree> tree_;
};

} // namespace quad_tree
