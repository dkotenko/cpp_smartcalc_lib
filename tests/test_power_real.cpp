#include <gtest/gtest.h>

#include <cmath>

#include "calc_error.h"
#include "calc_model.h"

using s21::CalcError;
using s21::CalcModel;

namespace {
constexpr double kEps = 1e-7;
}  // namespace

TEST(PowerReal, FractionalExponent) {
  auto r = CalcModel().Calculate("2^0.5");
  ASSERT_TRUE(r.Ok());
  EXPECT_NEAR(r.value, std::sqrt(2.0), kEps);
}

TEST(PowerReal, OddPower) {
  auto r = CalcModel().Calculate("9^1.5");
  ASSERT_TRUE(r.Ok());
  EXPECT_NEAR(r.value, 27.0, kEps);
}

TEST(PowerReal, NegativeExponent) {
  auto r = CalcModel().Calculate("4^-0.5");
  ASSERT_TRUE(r.Ok());
  EXPECT_NEAR(r.value, 0.5, kEps);
}

TEST(PowerReal, IntegerExponentStillInteger) {
  auto r = CalcModel().Calculate("2^10");
  ASSERT_TRUE(r.Ok());
  EXPECT_NEAR(r.value, 1024.0, kEps);
}

TEST(PowerReal, NegativeBaseNonIntegerExponentIsDomainError) {
  auto r = CalcModel().Calculate("(-8)^0.5");
  EXPECT_FALSE(r.Ok());
  EXPECT_EQ(r.error, CalcError::kDomainError);
}
