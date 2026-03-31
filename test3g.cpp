#include "BitString.h"
#include "Object.h"
#include "Set.h"
#include <gtest/gtest.h>

// --- Тести для класу Object ---

TEST(ObjectTest, CounterIncrementsOnCreation) {
  int startCount = Object::getCount();
  {
    Object obj1;
    Object obj2;
    EXPECT_EQ(Object::getCount(), startCount + 2);
  }
  EXPECT_EQ(Object::getCount(), startCount);
}

// --- Тести для класу BitString ---

TEST(BitStringTest, ConstructorAndInitialization) {
  BitString bs(1, 10);
  EXPECT_EQ(bs.getHigh(), 1);
  EXPECT_EQ(bs.getLow(), 10);
}

TEST(BitStringTest, BitwiseNOT) {
  BitString bs(0, 0);
  BitString result = ~bs;
  // Очікуємо всі одиниці (32-бітні маски)
  EXPECT_EQ(result.getHigh(), 0xFFFFFFFFUL);
  EXPECT_EQ(result.getLow(), 0xFFFFFFFFUL);
}

TEST(BitStringTest, BitwiseAND) {
  BitString bs1(0xF, 0xF);
  BitString bs2(0x3, 0x3);
  BitString result = bs1 & bs2;
  EXPECT_EQ(result.getHigh(), 0x3);
  EXPECT_EQ(result.getLow(), 0x3);
}

TEST(BitStringTest, ShiftLeft) {
  BitString bs(0, 1);
  bs <<= 4;
  EXPECT_EQ(bs.getLow(), 16); // 1 * 2^4
}

TEST(BitStringTest, IncrementDecrement) {
  BitString bs(0, 10);
  ++bs;
  EXPECT_EQ(bs.getLow(), 11);
  bs--;
  EXPECT_EQ(bs.getLow(), 10);
}

// --- Тести для класу Set ---

TEST(SetTest, IncludeAndContains) {
  Set s;
  s.include(10);
  s.include(63);
  EXPECT_TRUE(s.contains(10));
  EXPECT_TRUE(s.contains(63));
  EXPECT_FALSE(s.contains(0));
}

TEST(SetTest, OutOfRangeThrows) {
  Set s;
  EXPECT_THROW(s.include(65), std::out_of_range);
  EXPECT_THROW(s.contains(-1), std::out_of_range);
}

TEST(SetTest, CountElements) {
  Set s;
  s.include(1);
  s.include(2);
  s.include(60);
  EXPECT_EQ(s.count(), 3);
}

TEST(SetTest, UnionOperation) {
  Set s1(1); // {1}
  Set s2(2); // {2}
  Set result = s1 + s2;
  EXPECT_TRUE(result.contains(1));
  EXPECT_TRUE(result.contains(2));
  EXPECT_EQ(result.count(), 2);
}

TEST(SetTest, IntersectionOperation) {
  Set s1;
  s1.include(1);
  s1.include(2);
  Set s2;
  s2.include(2);
  s2.include(3);
  Set result = s1 * s2;
  EXPECT_FALSE(result.contains(1));
  EXPECT_TRUE(result.contains(2));
  EXPECT_FALSE(result.contains(3));
}

TEST(SetTest, DifferenceOperation) {
  Set s1;
  s1.include(1);
  s1.include(2);
  Set s2;
  s2.include(2);
  Set result = s1 - s2;
  EXPECT_TRUE(result.contains(1));
  EXPECT_FALSE(result.contains(2));
}

TEST(SetTest, SymmetricDifference) {
  Set s1;
  s1.include(1);
  s1.include(2);
  Set s2;
  s2.include(2);
  s2.include(3);
  s1 ^= s2;
  EXPECT_TRUE(s1.contains(1));
  EXPECT_FALSE(s1.contains(2));
  EXPECT_TRUE(s1.contains(3));
}

int main(int argc, char **argv) {
  ::testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}