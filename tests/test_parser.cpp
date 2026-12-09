#include <gtest/gtest.h>

#include "parser.h"
#include "tokenizer.h"

using s21::CalcError;
using s21::Parser;
using s21::Tokenizer;

namespace {
CalcError ParseExpr(const std::string& expr) {
  auto tokens = Tokenizer().Tokenize(expr);
  if (tokens.error != CalcError::kOk) return tokens.error;
  return Parser().ToRpn(tokens.tokens).error;
}
}  // namespace

TEST(Parser, SimpleBinaryOk) { EXPECT_EQ(ParseExpr("1+2"), CalcError::kOk); }

TEST(Parser, NestedParensOk) {
  EXPECT_EQ(ParseExpr("((1+2)*(3-4))"), CalcError::kOk);
}

TEST(Parser, UnaryChainOk) { EXPECT_EQ(ParseExpr("--5"), CalcError::kOk); }

TEST(Parser, UnaryChainMixedOk) {
  EXPECT_EQ(ParseExpr("-+-5"), CalcError::kOk);
}

TEST(Parser, FunctionOfExpressionOk) {
  EXPECT_EQ(ParseExpr("sin(cos(x))"), CalcError::kOk);
}

TEST(Parser, MismatchedParensMissingClose) {
  EXPECT_EQ(ParseExpr("(1+2"), CalcError::kMismatchedParens);
}

TEST(Parser, MismatchedParensExtraClose) {
  EXPECT_EQ(ParseExpr("1+2)"), CalcError::kMismatchedParens);
}

TEST(Parser, TwoOperandsInARowIsInvalid) {
  EXPECT_EQ(ParseExpr("1 2"), CalcError::kInvalidSyntax);
}

TEST(Parser, TwoBinaryOperatorsInARowIsInvalid) {
  EXPECT_EQ(ParseExpr("1**2"), CalcError::kInvalidSyntax);
}

TEST(Parser, TrailingOperatorIsInvalid) {
  EXPECT_EQ(ParseExpr("1+"), CalcError::kInvalidSyntax);
}

TEST(Parser, EmptyParensIsInvalid) {
  EXPECT_EQ(ParseExpr("()"), CalcError::kInvalidSyntax);
}

TEST(Parser, FunctionWithoutParensIsInvalid) {
  EXPECT_EQ(ParseExpr("sin 1"), CalcError::kInvalidSyntax);
}

TEST(Parser, FunctionWithoutArgumentIsInvalid) {
  EXPECT_EQ(ParseExpr("sin()"), CalcError::kInvalidSyntax);
}

TEST(Parser, LeadingBinaryOperatorIsInvalid) {
  EXPECT_EQ(ParseExpr("*5"), CalcError::kInvalidSyntax);
}

TEST(Parser, RpnOrderForSimpleAddition) {
  auto tokens = Tokenizer().Tokenize("1+2*3");
  auto parsed = Parser().ToRpn(tokens.tokens);
  ASSERT_EQ(parsed.error, CalcError::kOk);
  ASSERT_EQ(parsed.rpn.size(), 5u);
  // Expect RPN: 1 2 3 * +
  using s21::OperatorType;
  using s21::TokenType;
  EXPECT_EQ(parsed.rpn[0].type, TokenType::kNumber);
  EXPECT_EQ(parsed.rpn[1].type, TokenType::kNumber);
  EXPECT_EQ(parsed.rpn[2].type, TokenType::kNumber);
  EXPECT_EQ(parsed.rpn[3].op, OperatorType::kMul);
  EXPECT_EQ(parsed.rpn[4].op, OperatorType::kAdd);
}

TEST(Parser, PowerIsRightAssociative) {
  // 2^3^2 should evaluate as 2^(3^2) -> RPN: 2 3 2 ^ ^
  auto tokens = Tokenizer().Tokenize("2^3^2");
  auto parsed = Parser().ToRpn(tokens.tokens);
  ASSERT_EQ(parsed.error, CalcError::kOk);
  using s21::TokenType;
  ASSERT_EQ(parsed.rpn.size(), 5u);
  EXPECT_EQ(parsed.rpn[3].type, TokenType::kOperator);
  EXPECT_EQ(parsed.rpn[4].type, TokenType::kOperator);
}
