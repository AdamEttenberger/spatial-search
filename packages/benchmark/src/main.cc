#include <benchmark/registration.h>
#include <benchmark/state.h>

#include <algorithm>
#include <array>
#include <random>
#include <ranges>
#include <span>
#include <string>
#include <vector>

#include <api/api.h>
#include <core/heap.h>

#include <brute_force/brute_force.h>

namespace {

struct Sample {
  api::Circle target;
  std::vector<api::Scalar> expected_distances;
  std::span<api::vec2> output;
  std::size_t found;
};

constexpr std::size_t POINT_COUNT = 5'000'000;
constexpr std::size_t SAMPLE_COUNT = 1'000;
constexpr std::size_t MAX_KNN = 200;

api::Registry registry;
std::array<api::vec2, POINT_COUNT> points;
std::array<Sample, SAMPLE_COUNT> samples;
std::array<api::vec2, SAMPLE_COUNT * MAX_KNN> output_buffer;

std::vector<api::Scalar> solve_expected_distances(const api::Circle& target, std::size_t limit) {
  std::vector<api::Scalar> results;
  results.reserve(limit);
  std::vector<api::vec2> found_points(limit);
  const std::size_t found = brute_force::find_nearest_points(std::span{points}, target, std::span{found_points});
  std::ranges::copy(
    found_points | std::views::take(found) | std::views::transform([&target](api::vec2 point) -> api::Scalar {
      return target.origin.distance(point);
    }),
    std::back_inserter(results));
  std::ranges::sort(results);
  return results;
}

} // namespace

void register_all_algorithms(api::Registry&); // cmake/src/algorithms.cc.in

static void BM_Algorithm(benchmark::State& state, api::Algorithm& test_case) {
  test_case.setup(std::span(points));
  // Perform setup here
  for (auto _ : state) {
    for (auto& sample : samples) {
      sample.found = test_case.query(sample.target, sample.output);
    }
  }
  state.SetLabel(std::string{test_case.name()});

  for (const Sample& sample : samples) {
    std::vector<api::Scalar> actual_distances =
      sample.output
      | std::views::take(sample.found)
      | std::views::transform([&target = sample.target.origin](const api::vec2& point) {
          return target.distance(point);
        })
      | std::ranges::to<std::vector>();
    std::ranges::sort(actual_distances);
    if (actual_distances != sample.expected_distances) {
      std::vector<api::Scalar> diff;
      std::ranges::set_symmetric_difference(actual_distances, sample.expected_distances, std::back_inserter(diff));
      state.SkipWithError("Algorithm produced an incorrect result");
    }
  }
}

void GlobalSetup() {
  register_all_algorithms(registry);

  auto rng = std::mt19937(1337);
  std::uniform_int_distribution<std::size_t> dist_index(0uz, 100uz);
  std::uniform_real_distribution<api::Scalar> dist_position(-1000.0, 1000.0);
  std::uniform_real_distribution<api::Scalar> dist_radius(0.0, 200.0);
  for (api::vec2& point : points) {
    point = api::vec2{
      .x = dist_position(rng),
      .y = dist_position(rng),
    };
  }
  std::size_t output_offset = 0;
  for (Sample& sample : samples) {
    const api::Circle target{
      .origin =
        api::vec2{
          .x = dist_position(rng),
          .y = dist_position(rng),
        },
      .radius = dist_radius(rng),
    };
    const std::span<api::vec2> output(output_buffer.begin() + output_offset, dist_index(rng));
    output_offset += output.size();
    sample = Sample{
      .target = target,
      .expected_distances = solve_expected_distances(target, output.size()),
      .output = output,
    };
  }

  for (api::Algorithm& algorithm : registry.records()) {
    benchmark::RegisterBenchmark("BM_Algorithm", [&test_case = algorithm](benchmark::State& state) {
      BM_Algorithm(state, test_case);
    });
  }
}

void GlobalTeardown() {}

int main(int argc, char** argv) {
  benchmark::MaybeReenterWithoutASLR(argc, argv);
  benchmark::Initialize(&argc, argv);
  if (benchmark::ReportUnrecognizedArguments(argc, argv)) {
    return 1;
  }

  GlobalSetup();
  benchmark::RunSpecifiedBenchmarks();
  GlobalTeardown();

  benchmark::Shutdown();
  return 0;
}
