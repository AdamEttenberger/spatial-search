#include <brute_force/algorithm.h>

#include <cstddef>
#include <span>
#include <string_view>

#include <core/math.h>

#include <brute_force/find_nearest_points.h>

namespace brute_force {

BruteForceAlgorithm::~BruteForceAlgorithm() = default;

std::string_view BruteForceAlgorithm::name() const { return "BruteForceAlgorithm"; }

void BruteForceAlgorithm::setup(const std::span<const vec2> points) { points_.emplace(std::from_range, points); }
void BruteForceAlgorithm::teardown() { points_.reset(); }

std::size_t BruteForceAlgorithm::query(const Circle& target, const std::span<vec2> results) {
  return find_nearest_points(std::span{*points_}, target, results);
}

} // namespace brute_force

extern "C" void register_brute_force(api::Registry& registry) { registry.add<brute_force::BruteForceAlgorithm>(); }
