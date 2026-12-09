#include "evaluator.h"

#include <cmath>
#include <vector>

namespace s21 {

namespace {

EvalResult ApplyBinary(OperatorType op, double a, double b) {
  EvalResult result;
  switch (op) {
    case OperatorType::kAdd:
      result.value = a + b;
      break;
    case OperatorType::kSub:
      result.value = a - b;
      break;
    case OperatorType::kMul:
      result.value = a * b;
      break;
    case OperatorType::kDiv:
      if (b == 0.0) {
        result.error = CalcError::kDivisionByZero;
      } else {
        result.value = a / b;
      }
      break;
    case OperatorType::kMod:
      if (b == 0.0) {
        result.error = CalcError::kDivisionByZero;
      } else {
        result.value = std::fmod(a, b);
      }
      break;
    case OperatorType::kPow:
      result.value = std::pow(a, b);
      if (std::isnan(result.value)) result.error = CalcError::kDomainError;
      break;
    case OperatorType::kUnaryPlus:
    case OperatorType::kUnaryMinus:
      break;  // handled by caller as unary
  }
  return result;
}

EvalResult ApplyUnary(OperatorType op, double a) {
  EvalResult result;
  result.value = (op == OperatorType::kUnaryMinus) ? -a : a;
  return result;
}

EvalResult ApplyFunction(FunctionType func, double a) {
  EvalResult result;
  switch (func) {
    case FunctionType::kSin:
      result.value = std::sin(a);
      break;
    case FunctionType::kCos:
      result.value = std::cos(a);
      break;
    case FunctionType::kTan:
      result.value = std::tan(a);
      break;
    case FunctionType::kAsin:
      if (a < -1.0 || a > 1.0) {
        result.error = CalcError::kDomainError;
      } else {
        result.value = std::asin(a);
      }
      break;
    case FunctionType::kAcos:
      if (a < -1.0 || a > 1.0) {
        result.error = CalcError::kDomainError;
      } else {
        result.value = std::acos(a);
      }
      break;
    case FunctionType::kAtan:
      result.value = std::atan(a);
      break;
    case FunctionType::kSqrt:
      if (a < 0.0) {
        result.error = CalcError::kDomainError;
      } else {
        result.value = std::sqrt(a);
      }
      break;
    case FunctionType::kLn:
      if (a <= 0.0) {
        result.error = CalcError::kDomainError;
      } else {
        result.value = std::log(a);
      }
      break;
    case FunctionType::kLog:
      if (a <= 0.0) {
        result.error = CalcError::kDomainError;
      } else {
        result.value = std::log10(a);
      }
      break;
  }
  return result;
}

}  // namespace

EvalResult Evaluator::Evaluate(const std::vector<Token>& rpn, double x) const {
  std::vector<double> stack;

  for (const Token& token : rpn) {
    switch (token.type) {
      case TokenType::kNumber:
        stack.push_back(token.number);
        break;
      case TokenType::kVariable:
        stack.push_back(x);
        break;
      case TokenType::kFunction: {
        if (stack.empty()) return {0.0, CalcError::kInvalidSyntax};
        const double a = stack.back();
        stack.pop_back();
        const EvalResult applied = ApplyFunction(token.func, a);
        if (applied.error != CalcError::kOk) return applied;
        stack.push_back(applied.value);
        break;
      }
      case TokenType::kOperator: {
        if (token.op == OperatorType::kUnaryPlus ||
            token.op == OperatorType::kUnaryMinus) {
          if (stack.empty()) return {0.0, CalcError::kInvalidSyntax};
          const double a = stack.back();
          stack.pop_back();
          stack.push_back(ApplyUnary(token.op, a).value);
        } else {
          if (stack.size() < 2) return {0.0, CalcError::kInvalidSyntax};
          const double b = stack.back();
          stack.pop_back();
          const double a = stack.back();
          stack.pop_back();
          const EvalResult applied = ApplyBinary(token.op, a, b);
          if (applied.error != CalcError::kOk) return applied;
          stack.push_back(applied.value);
        }
        break;
      }
      case TokenType::kLParen:
      case TokenType::kRParen:
        return {0.0, CalcError::kInvalidSyntax};
    }
  }

  if (stack.size() != 1) return {0.0, CalcError::kInvalidSyntax};
  return {stack.back(), CalcError::kOk};
}

}  // namespace s21
