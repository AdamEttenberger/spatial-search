#include <gtest/gtest.h>

#include <array>
#include <cstddef>
#include <limits>
#include <vector>

#include <uniform_grid/uniform_grid.h>

#include <core/math.h>

TEST(UniformGridDeathTest, NoPoints) {
  EXPECT_EXIT(
    {
      std::vector<vec2> points;
      uniform_grid::UniformGrid grid(points);
      exit(0);
    },
    ::testing::ExitedWithCode(0),
    ".*" // Matches any stderr output
  );
}

TEST(UniformGridTest, QueryNoPoints) {
  std::vector<vec2> points;
  uniform_grid::UniformGrid grid(points);
  Circle target = {
    .origin = vec2{},
    .radius = 0.0_scalar,
  };
  std::array<vec2, 1> output = {
    {std::numeric_limits<Scalar>::signaling_NaN(), std::numeric_limits<Scalar>::signaling_NaN()},
  };
  const std::size_t found = grid.query_unordered(target, output);
  EXPECT_EQ(found, 0);
}

TEST(UniformGridTest, QuerySinglePointAtOrigin) {
  std::vector<vec2> points = {vec2{}};
  uniform_grid::UniformGrid grid(points);
  Circle target = {
    .origin = vec2{},
    .radius = 0.0_scalar,
  };
  std::array<vec2, 1> output = {
    {std::numeric_limits<Scalar>::signaling_NaN(), std::numeric_limits<Scalar>::signaling_NaN()},
  };
  const std::size_t found = grid.query_unordered(target, output);
  EXPECT_EQ(found, 1);
  EXPECT_EQ(output[0], (vec2{}));
}

TEST(UniformGridTest, QueryPointAtTargetEdgeWithPrecisionError) {
  const vec2 expected{51.0_scalar, 0.0_scalar};
  std::vector<vec2> points = {
    vec2{},
    vec2{68.0_scalar, 0.0_scalar},
    expected,
  };
  uniform_grid::UniformGrid grid(points);
  Circle target = {
    .origin = vec2{50.0_scalar, 0.0_scalar},
    .radius = 1.0_scalar,
  };
  std::array<vec2, 1> output = {
    {std::numeric_limits<Scalar>::signaling_NaN(), std::numeric_limits<Scalar>::signaling_NaN()},
  };
  const std::size_t found = grid.query_unordered(target, output);
  EXPECT_EQ(found, 1);
  EXPECT_EQ(output[0], expected);
}
