#include <brute_force/algorithm.h>

#include <cstddef>
#include <span>
#include <string_view>

#include <core/math.h>

namespace brute_force {

BruteForceAlgorithm::~BruteForceAlgorithm() = default;

std::string_view BruteForceAlgorithm::name() const { return "BruteForceAlgorithm"; }

void BruteForceAlgorithm::setup(std::span<const vec2> points) { impl_.emplace(points); }
void BruteForceAlgorithm::teardown() { impl_.reset(); }

std::size_t BruteForceAlgorithm::query(const Circle& target, std::span<vec2> results) {
  return impl_->query_unordered(target, results);
}

} // namespace brute_force

extern "C" void register_brute_force(api::Registry& registry) { registry.add<brute_force::BruteForceAlgorithm>(); }
