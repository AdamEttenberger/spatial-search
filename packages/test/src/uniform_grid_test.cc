#include <gtest/gtest.h>

#include <uniform_grid/grid.h>

TEST(UniformGridDeathTest, NoPoints) {
  EXPECT_EXIT(
    {
      std::vector<vec2> points;
      uniform_grid::Grid grid(points);
      exit(0);
    },
    ::testing::ExitedWithCode(0),
    ".*" // Matches any stderr output
  );
}
