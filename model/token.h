#ifndef SRC_MODEL_TOKEN_H_
#define SRC_MODEL_TOKEN_H_

namespace s21 {

enum class TokenType {
  kNumber,
  kVariable,
  kOperator,
  kFunction,
  kLParen,
  kRParen,
};

enum class OperatorType {
  kAdd,
  kSub,
  kMul,
  kDiv,
  kPow,
  kMod,
  kUnaryPlus,
  kUnaryMinus,
};

enum class FunctionType {
  kSin,
  kCos,
  kTan,
  kAsin,
  kAcos,
  kAtan,
  kSqrt,
  kLn,
  kLog,
};

struct Token {
  TokenType type;
  double number = 0.0;
  OperatorType op = OperatorType::kAdd;
  FunctionType func = FunctionType::kSin;
};

}  // namespace s21

#endif  // SRC_MODEL_TOKEN_H_
