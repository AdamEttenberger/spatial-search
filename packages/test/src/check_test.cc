#include <gtest/gtest.h>

#include <core/check.h>

TEST(Check, PassesWhenConditionIsTrue) {
  EXPECT_NO_FATAL_FAILURE(CHECK(true));
  EXPECT_NO_FATAL_FAILURE(CHECK(1 == 1, "Should pass"));
}

TEST(Check, AbortsWhenConditionIsFalse) {
  EXPECT_DEATH(CHECK(false), "CHECK failed: false");
}

TEST(Check, AbortsWithMessageWhenConditionIsFalse) {
  EXPECT_DEATH(CHECK(false, "Expected failure"), "CHECK failed: false - Expected failure");
}

TEST(Check, EvaluatesExpressionExactlyOnce) {
  int count = 0;
  EXPECT_NO_FATAL_FAILURE(CHECK(++count == 1));
  EXPECT_EQ(count, 1);
}
