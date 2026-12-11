#include <cstddef>
#include <optional>
#include <span>
#include <string_view>
#include <vector>

#include <api/api.h>

#include <brute_force/brute_force.h>

namespace brute_force {

using namespace api;

struct BruteForceAlgorithm final : public Algorithm {
  ~BruteForceAlgorithm() override = default;

  std::string_view name() const override { return "BruteForceAlgorithm"; }

  virtual void setup(const std::span<const vec2> points) { points_.emplace(std::from_range, points); }
  virtual void teardown() { points_.reset(); }

  std::size_t query(const Circle& target, const std::span<vec2> results) {
    return find_nearest_points(std::span{*points_}, target, results);
  }

 private:
  std::optional<std::vector<api::vec2>> points_;
};

} // namespace brute_force

extern "C" void register_brute_force(api::Registry& registry) { registry.add<brute_force::BruteForceAlgorithm>(); }
