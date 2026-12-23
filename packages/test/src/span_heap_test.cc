#include <gtest/gtest.h>

#include <array>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <vector>

#include <core/span_heap.h>

#include <core/math.h>
#include <core/util.h>

TEST(SpanHeapTest, Empty) {
  core::SpanHeap<uint8_t, uint8_t> heap;
  EXPECT_EQ(heap.capacity(), 0uz);
  EXPECT_EQ(heap.size(), 0uz);
  EXPECT_TRUE(heap.full());
  EXPECT_TRUE(heap.should_prune_group('a'));
  EXPECT_TRUE(heap.should_prune_group('z'));
  heap.add('a', 'a');
  EXPECT_EQ(heap.size(), 0uz);
  EXPECT_EQ(heap.sort_and_release(), 0uz);
  EXPECT_EQ(heap.capacity(), 0uz);
  EXPECT_EQ(heap.size(), 0uz);
}

TEST(SpanHeapTest, PartiallyOrderedResults) {
  std::array<uint8_t, 4> output;
  core::SpanHeap<uint8_t, uint8_t> heap(output);
  {
    for (const uint8_t value : {'b', 'a'}) {
      heap.add(value, value);
    }
  }
  EXPECT_EQ(heap.capacity(), 4uz);
  EXPECT_EQ(heap.size(), 2uz);
  EXPECT_EQ(heap.top_priority(), 'b');
  EXPECT_FALSE(heap.full());
  EXPECT_FALSE(heap.should_prune_group('a'));
  EXPECT_FALSE(heap.should_prune_group('z'));
  EXPECT_EQ(heap.sort_and_release(), 2uz);
  EXPECT_EQ(output[0], 'a');
  EXPECT_EQ(output[1], 'b');
  EXPECT_EQ(heap.capacity(), 0uz);
  EXPECT_EQ(heap.size(), 0uz);
}

TEST(SpanHeapTest, FullOrderedResults) {
  std::array<uint8_t, 4> output;
  core::SpanHeap<uint8_t, uint8_t> heap(output);
  {
    for (const uint8_t value : {'e', 'b', 'a', 'c', 'd', 'f'}) {
      heap.add(value, value);
    }
  }
  EXPECT_EQ(heap.capacity(), 4uz);
  EXPECT_EQ(heap.size(), 4uz);
  EXPECT_EQ(heap.top_priority(), 'd');
  EXPECT_TRUE(heap.full());
  EXPECT_FALSE(heap.should_prune_group('a'));
  EXPECT_TRUE(heap.should_prune_group(heap.top_priority()));
  EXPECT_TRUE(heap.should_prune_group('z'));
  EXPECT_EQ(heap.sort_and_release(), 4uz);
  EXPECT_EQ(output[0], 'a');
  EXPECT_EQ(output[1], 'b');
  EXPECT_EQ(output[2], 'c');
  EXPECT_EQ(output[3], 'd');
  EXPECT_EQ(heap.capacity(), 0uz);
  EXPECT_EQ(heap.size(), 0uz);
}
