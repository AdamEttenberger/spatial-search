#include <benchmark/registration.h>
#include <benchmark/state.h>

#include <algorithm>
#include <cstddef>
#include <format>
#include <ranges>
#include <span>
#include <string>
#include <utility>
#include <vector>

#include <api/api.h>
#include <core/core.h>

#include "algorithm_benchmark.h"

namespace {

void enforce_timezone() {
#if WIN32
  _putenv_s("TZ", "UTC");
  _tzset();
#else
  setenv("TZ", "UTC", 1);
  tzset();
#endif
}

static void BM_Setup(
  benchmark::State& state,
  api::Algorithm& algorithm,
  const algorithm_benchmark::TestConfig& config
) {
  for (auto _ : state) {
    algorithm.setup(config.points);
    state.PauseTiming();
    algorithm.teardown();
    state.ResumeTiming();
  }
}

static void BM_Query(
  benchmark::State& state,
  api::Algorithm& algorithm,
  const algorithm_benchmark::TestConfig& config
) {
  algorithm.setup(config.points);
  scope_exit guard([&algorithm]() {
    algorithm.teardown();
  });
  std::vector<algorithm_benchmark::TestResult> results;
  using iteration_type = decltype(state.iterations());
  iteration_type max_results = 0;

  {
    std::vector<std::size_t> found_counts;
    std::vector<std::vector<vec2>> found_points;
    found_counts.resize(config.test_cases.size());
    found_points.resize(config.test_cases.size());
    for (const auto& [index, points] : found_points | std::views::enumerate) {
      points.resize(config.test_cases[index].query_limit);
    }
    auto staging_results = std::views::zip(found_counts, found_points);

    {
      std::size_t index = 0;
      for (auto _ : state) {
        const algorithm_benchmark::TestCase test_case = config.test_cases[index];
        auto staging_result = staging_results[index];
        std::get<std::size_t&>(staging_result) =
          algorithm.query_unordered(test_case.target, std::span{std::get<std::vector<vec2>&>(staging_result)});
        ++index;
        if (index == config.test_cases.size()) {
          index = 0;
        }
      }
      max_results = std::min<iteration_type>(static_cast<iteration_type>(config.test_cases.size()), state.iterations());
    }

    results.reserve(max_results);
    for (iteration_type iteration : std::views::iota(0, max_results)) {
      auto staging_result = staging_results[iteration];
      auto& stanging_points = std::get<std::vector<vec2>&>(staging_result);
      const std::size_t stanging_point_count = std::get<std::size_t&>(staging_result);
      stanging_points.resize(stanging_point_count);
      results.emplace_back(std::move(stanging_points), stanging_point_count);
    }
  }

  {
    for (const auto& [index, test_case] : config.test_cases | std::views::take(max_results) | std::views::enumerate) {
      if (!test_case.validate(results[index])) {
        state.SkipWithError("Algorithm produced an incorrect result");
        return;
      }
    }
    state.SetItemsProcessed(state.iterations());
  }
}

} // namespace

int main(int argc, char** argv) {
  enforce_timezone();
  benchmark::MaybeReenterWithoutASLR(argc, argv);
  benchmark::Initialize(&argc, argv);
  if (benchmark::ReportUnrecognizedArguments(argc, argv)) {
    return 1;
  }

  algorithm_benchmark::Harness harness;
  for (api::Algorithm& algorithm : harness.algorithms()) {
    for (const algorithm_benchmark::TestConfig& config : harness.configs()) {
      benchmark::RegisterBenchmark(
        std::format("{}/BM_Setup/{}", algorithm.name(), config.label),
        BM_Setup,
        std::ref(algorithm),
        std::cref(config)
      );
    }
    for (const algorithm_benchmark::TestConfig& config : harness.configs()) {
      benchmark::RegisterBenchmark(
        std::format("{}/BM_Query/{}", algorithm.name(), config.label),
        BM_Query,
        std::ref(algorithm),
        std::cref(config)
      );
    }
  }

  benchmark::SetDefaultTimeUnit(benchmark::kNanosecond);
  benchmark::RunSpecifiedBenchmarks();
  benchmark::Shutdown();
  return 0;
}
