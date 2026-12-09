#include <gtest/gtest.h>

#include <string>

#include "tokenizer.h"

using s21::CalcError;
using s21::OperatorType;
using s21::Tokenizer;
using s21::TokenType;

TEST(Tokenizer, EmptyExpressionIsError) {
  auto result = Tokenizer().Tokenize("");
  EXPECT_EQ(result.error, CalcError::kEmptyExpression);
}

TEST(Tokenizer, TooLongExpressionIsError) {
  const std::string expr(256, '1');
  auto result = Tokenizer().Tokenize(expr);
  EXPECT_EQ(result.error, CalcError::kTooLong);
}

TEST(Tokenizer, MaxLengthExpressionAccepted) {
  std::string expr(255, '1');
  auto result = Tokenizer().Tokenize(expr);
  EXPECT_EQ(result.error, CalcError::kOk);
}

TEST(Tokenizer, SimpleNumber) {
  auto result = Tokenizer().Tokenize("42");
  ASSERT_EQ(result.error, CalcError::kOk);
  ASSERT_EQ(result.tokens.size(), 1u);
  EXPECT_EQ(result.tokens[0].type, TokenType::kNumber);
  EXPECT_DOUBLE_EQ(result.tokens[0].number, 42.0);
}

TEST(Tokenizer, DecimalNumber) {
  auto result = Tokenizer().Tokenize("3.14159");
  ASSERT_EQ(result.error, CalcError::kOk);
  ASSERT_EQ(result.tokens.size(), 1u);
  EXPECT_DOUBLE_EQ(result.tokens[0].number, 3.14159);
}

TEST(Tokenizer, ExponentialNotationLowerE) {
  auto result = Tokenizer().Tokenize("1e-5");
  ASSERT_EQ(result.error, CalcError::kOk);
  ASSERT_EQ(result.tokens.size(), 1u);
  EXPECT_DOUBLE_EQ(result.tokens[0].number, 1e-5);
}

TEST(Tokenizer, ExponentialNotationUpperEPlus) {
  auto result = Tokenizer().Tokenize("2.5E+3");
  ASSERT_EQ(result.error, CalcError::kOk);
  ASSERT_EQ(result.tokens.size(), 1u);
  EXPECT_DOUBLE_EQ(result.tokens[0].number, 2500.0);
}

TEST(Tokenizer, VariableX) {
  auto result = Tokenizer().Tokenize("x");
  ASSERT_EQ(result.error, CalcError::kOk);
  ASSERT_EQ(result.tokens.size(), 1u);
  EXPECT_EQ(result.tokens[0].type, TokenType::kVariable);
}

TEST(Tokenizer, FunctionNames) {
  for (const std::string& name :
       {"sin", "cos", "tan", "asin", "acos", "atan", "sqrt", "ln", "log"}) {
    auto result = Tokenizer().Tokenize(name + "(1)");
    EXPECT_EQ(result.error, CalcError::kOk) << name;
    ASSERT_GE(result.tokens.size(), 1u) << name;
    EXPECT_EQ(result.tokens[0].type, TokenType::kFunction) << name;
  }
}

TEST(Tokenizer, ModKeyword) {
  auto result = Tokenizer().Tokenize("5 mod 2");
  ASSERT_EQ(result.error, CalcError::kOk);
  ASSERT_EQ(result.tokens.size(), 3u);
  EXPECT_EQ(result.tokens[1].type, TokenType::kOperator);
  EXPECT_EQ(result.tokens[1].op, OperatorType::kMod);
}

TEST(Tokenizer, UnaryMinusAtStart) {
  auto result = Tokenizer().Tokenize("-5");
  ASSERT_EQ(result.error, CalcError::kOk);
  ASSERT_EQ(result.tokens.size(), 2u);
  EXPECT_EQ(result.tokens[0].op, OperatorType::kUnaryMinus);
}

TEST(Tokenizer, UnaryPlusAfterOperator) {
  auto result = Tokenizer().Tokenize("3*+2");
  ASSERT_EQ(result.error, CalcError::kOk);
  ASSERT_EQ(result.tokens.size(), 4u);
  EXPECT_EQ(result.tokens[1].op, OperatorType::kMul);
  EXPECT_EQ(result.tokens[2].op, OperatorType::kUnaryPlus);
}

TEST(Tokenizer, BinaryMinusAfterNumber) {
  auto result = Tokenizer().Tokenize("5-2");
  ASSERT_EQ(result.error, CalcError::kOk);
  ASSERT_EQ(result.tokens.size(), 3u);
  EXPECT_EQ(result.tokens[1].op, OperatorType::kSub);
}

TEST(Tokenizer, UnknownIdentifierIsError) {
  auto result = Tokenizer().Tokenize("foo(1)");
  EXPECT_EQ(result.error, CalcError::kUnknownToken);
}

TEST(Tokenizer, UnknownCharacterIsError) {
  auto result = Tokenizer().Tokenize("5 & 2");
  EXPECT_EQ(result.error, CalcError::kUnknownToken);
}

TEST(Tokenizer, Parentheses) {
  auto result = Tokenizer().Tokenize("(1+2)");
  ASSERT_EQ(result.error, CalcError::kOk);
  EXPECT_EQ(result.tokens.front().type, TokenType::kLParen);
  EXPECT_EQ(result.tokens.back().type, TokenType::kRParen);
}
