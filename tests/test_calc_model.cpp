#include <gtest/gtest.h>

#include <cmath>

#include "calc_model.h"

using s21::CalcError;
using s21::CalcModel;

namespace {
constexpr double kEps = 1e-7;
}

TEST(CalcModel, Addition) {
  auto r = CalcModel().Calculate("2+3");
  ASSERT_TRUE(r.Ok());
  EXPECT_NEAR(r.value, 5.0, kEps);
}

TEST(CalcModel, Subtraction) {
  auto r = CalcModel().Calculate("5-3");
  ASSERT_TRUE(r.Ok());
  EXPECT_NEAR(r.value, 2.0, kEps);
}

TEST(CalcModel, Multiplication) {
  auto r = CalcModel().Calculate("4*2.5");
  ASSERT_TRUE(r.Ok());
  EXPECT_NEAR(r.value, 10.0, kEps);
}

TEST(CalcModel, Division) {
  auto r = CalcModel().Calculate("7/2");
  ASSERT_TRUE(r.Ok());
  EXPECT_NEAR(r.value, 3.5, kEps);
}

TEST(CalcModel, DivisionByZero) {
  auto r = CalcModel().Calculate("1/0");
  EXPECT_EQ(r.error, CalcError::kDivisionByZero);
}

TEST(CalcModel, ModByZero) {
  auto r = CalcModel().Calculate("1 mod 0");
  EXPECT_EQ(r.error, CalcError::kDivisionByZero);
}

TEST(CalcModel, Power) {
  auto r = CalcModel().Calculate("2^10");
  ASSERT_TRUE(r.Ok());
  EXPECT_NEAR(r.value, 1024.0, kEps);
}

TEST(CalcModel, PowerRightAssociative) {
  auto r = CalcModel().Calculate("2^3^2");  // 2^(3^2) = 2^9 = 512
  ASSERT_TRUE(r.Ok());
  EXPECT_NEAR(r.value, 512.0, kEps);
}

TEST(CalcModel, Modulus) {
  auto r = CalcModel().Calculate("7 mod 3");
  ASSERT_TRUE(r.Ok());
  EXPECT_NEAR(r.value, 1.0, kEps);
}

TEST(CalcModel, UnaryMinus) {
  auto r = CalcModel().Calculate("-5+3");
  ASSERT_TRUE(r.Ok());
  EXPECT_NEAR(r.value, -2.0, kEps);
}

TEST(CalcModel, UnaryPlus) {
  auto r = CalcModel().Calculate("+5-3");
  ASSERT_TRUE(r.Ok());
  EXPECT_NEAR(r.value, 2.0, kEps);
}

TEST(CalcModel, PrecedenceMulOverAdd) {
  auto r = CalcModel().Calculate("2+3*4");
  ASSERT_TRUE(r.Ok());
  EXPECT_NEAR(r.value, 14.0, kEps);
}

TEST(CalcModel, ParenthesesOverridePrecedence) {
  auto r = CalcModel().Calculate("(2+3)*4");
  ASSERT_TRUE(r.Ok());
  EXPECT_NEAR(r.value, 20.0, kEps);
}

TEST(CalcModel, Sin) {
  auto r = CalcModel().Calculate("sin(0)");
  ASSERT_TRUE(r.Ok());
  EXPECT_NEAR(r.value, 0.0, kEps);
}

TEST(CalcModel, Cos) {
  auto r = CalcModel().Calculate("cos(0)");
  ASSERT_TRUE(r.Ok());
  EXPECT_NEAR(r.value, 1.0, kEps);
}

TEST(CalcModel, Tan) {
  auto r = CalcModel().Calculate("tan(0)");
  ASSERT_TRUE(r.Ok());
  EXPECT_NEAR(r.value, 0.0, kEps);
}

TEST(CalcModel, Asin) {
  auto r = CalcModel().Calculate("asin(1)");
  ASSERT_TRUE(r.Ok());
  EXPECT_NEAR(r.value, M_PI / 2.0, kEps);
}

TEST(CalcModel, AsinDomainError) {
  auto r = CalcModel().Calculate("asin(2)");
  EXPECT_EQ(r.error, CalcError::kDomainError);
}

TEST(CalcModel, Acos) {
  auto r = CalcModel().Calculate("acos(1)");
  ASSERT_TRUE(r.Ok());
  EXPECT_NEAR(r.value, 0.0, kEps);
}

TEST(CalcModel, Atan) {
  auto r = CalcModel().Calculate("atan(1)");
  ASSERT_TRUE(r.Ok());
  EXPECT_NEAR(r.value, M_PI / 4.0, kEps);
}

TEST(CalcModel, Sqrt) {
  auto r = CalcModel().Calculate("sqrt(16)");
  ASSERT_TRUE(r.Ok());
  EXPECT_NEAR(r.value, 4.0, kEps);
}

TEST(CalcModel, SqrtDomainError) {
  auto r = CalcModel().Calculate("sqrt(-1)");
  EXPECT_EQ(r.error, CalcError::kDomainError);
}

TEST(CalcModel, Ln) {
  auto r = CalcModel().Calculate("ln(1)");
  ASSERT_TRUE(r.Ok());
  EXPECT_NEAR(r.value, 0.0, kEps);
}

TEST(CalcModel, LnDomainError) {
  auto r = CalcModel().Calculate("ln(0)");
  EXPECT_EQ(r.error, CalcError::kDomainError);
}

TEST(CalcModel, Log) {
  auto r = CalcModel().Calculate("log(100)");
  ASSERT_TRUE(r.Ok());
  EXPECT_NEAR(r.value, 2.0, kEps);
}

TEST(CalcModel, ExponentialNotationInput) {
  auto r = CalcModel().Calculate("1.5e2+1");
  ASSERT_TRUE(r.Ok());
  EXPECT_NEAR(r.value, 151.0, kEps);
}

TEST(CalcModel, VariableSubstitution) {
  auto r = CalcModel().Calculate("x^2+1", 3.0);
  ASSERT_TRUE(r.Ok());
  EXPECT_NEAR(r.value, 10.0, kEps);
}

TEST(CalcModel, VariableSubstitutionInFunction) {
  auto r = CalcModel().Calculate("sin(x)", 0.0);
  ASSERT_TRUE(r.Ok());
  EXPECT_NEAR(r.value, 0.0, kEps);
}

TEST(CalcModel, ComplexExpressionAccuracy) {
  auto r = CalcModel().Calculate("sqrt(2)*sqrt(2)");
  ASSERT_TRUE(r.Ok());
  EXPECT_NEAR(r.value, 2.0, kEps);
}

TEST(CalcModel, CompoundExpressionWithFunctionsAndVariable) {
  // cos(x)^2 + sin(x)^2 == 1 for any x
  auto r = CalcModel().Calculate("cos(x)^2+sin(x)^2", 1.2345);
  ASSERT_TRUE(r.Ok());
  EXPECT_NEAR(r.value, 1.0, kEps);
}

TEST(CalcModel, EmptyExpressionError) {
  auto r = CalcModel().Calculate("");
  EXPECT_EQ(r.error, CalcError::kEmptyExpression);
}

TEST(CalcModel, MalformedExpressionError) {
  auto r = CalcModel().Calculate("2+*3");
  EXPECT_EQ(r.error, CalcError::kInvalidSyntax);
}

TEST(CalcModel, TooLongExpressionError) {
  std::string expr(256, '1');
  auto r = CalcModel().Calculate(expr);
  EXPECT_EQ(r.error, CalcError::kTooLong);
}
