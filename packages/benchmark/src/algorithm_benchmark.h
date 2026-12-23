#pragma once

#include <algorithm>
#include <array>
#include <cstddef>
#include <ranges>
#include <span>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

#include <api/api.h>
#include <core/math.h>

#include "reference_algorithm.h"
#include "rng.h"
#include "util.h"

extern void register_all_algorithms(api::Registry&); // cmake/src/algorithms.cc.in

namespace algorithm_benchmark {

constexpr std::array<std::pair<std::string_view, std::size_t>, 3> POINT_LIMITS{{
  {"100K", 100'000},
  {"1M", 1'000'000},
  {"10M", 10'000'000},
}};

struct TestResult final {
  std::vector<vec2> found_points;
  std::size_t found;
};

struct TestCase final {
  Circle target;
  std::size_t query_limit;
  std::vector<Scalar> expected_distances;

  [[nodiscard]] bool validate(const TestResult& actual) const noexcept {
    if (actual.found != expected_distances.size() || actual.found > query_limit) {
      return false;
    }
    const std::vector<Scalar> actual_distances =
      compute_sorted_distances(target.origin, std::span(actual.found_points.begin(), actual.found));
    const bool result = actual_distances == expected_distances;
    if (!result) {
      // TODO:
      // if (debug) {
      //   std::vector<Scalar> diff;
      //   std::ranges::set_symmetric_difference(actual_distances, expected_distances, std::back_inserter(diff));
      //   append_log_file(diff);
      // }
    }
    return result;
  }
};

struct TestConfig final {
  std::string label;
  std::span<const vec2> points;
  std::vector<TestCase> test_cases;
};

template <std::size_t MAX_POINTS = 10'000'000, std::size_t MAX_TEST_CASES = 32>
struct Harness final {
  constexpr Harness() noexcept {
    register_all_algorithms(registry_);
    points_.reserve(MAX_POINTS);
    std::ranges::generate_n(std::back_inserter(points_), MAX_POINTS, [this]() {
      return rng_.position();
    });
    configs_.reserve(POINT_LIMITS.size());
    for (const auto [label, point_limit] : POINT_LIMITS) {
      configs_.emplace_back(make_config(label, point_limit));
    }
  }

  [[nodiscard]] auto algorithms() const noexcept { return registry_.records(); }
  [[nodiscard]] const std::span<const TestConfig> configs() const noexcept { return std::span(configs_); }

 private:
  [[nodiscard]] TestConfig make_config(std::string_view label, std::size_t point_count) noexcept {
    const std::span<const vec2> test_points(points_.begin(), point_count);
    std::vector<TestCase> test_cases;
    test_cases.reserve(MAX_TEST_CASES);
    {
      bool found_empty_test = false;
      ReferenceAlgorithm algorithm(test_points);
      for (std::size_t i = 0; i < MAX_TEST_CASES; ++i) {
        TestCase test_case = make_test_case(algorithm);
        // Bias for test that find points, allow at-most 1 test to be empty.
        if (test_case.expected_distances.empty()) {
          if (found_empty_test) {
            --i;
            continue;
          }
          found_empty_test = true;
        }
        test_cases.emplace_back(test_case);
      }
    }
    return TestConfig{
      .label = std::string(label),
      .points = test_points,
      .test_cases = std::move(test_cases),
    };
  }

  [[nodiscard]] TestCase make_test_case(ReferenceAlgorithm& algorithm) noexcept {
    TestCase test_case;
    test_case.target = rng_.circle();
    test_case.query_limit = rng_.query_limit();
    std::vector<vec2> output(test_case.query_limit);
    const std::size_t found = algorithm.query_unordered(test_case.target, std::span(output));
    test_case.expected_distances = compute_sorted_distances(test_case.target.origin, std::span(output.begin(), found));
    return test_case;
  }

  api::Registry registry_;
  RNG rng_;
  std::vector<vec2> points_;
  std::vector<TestConfig> configs_;
};

} // namespace algorithm_benchmark
