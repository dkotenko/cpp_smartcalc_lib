#include "parser.h"

#include <vector>

namespace s21 {

namespace {

int Precedence(OperatorType op) {
  switch (op) {
    case OperatorType::kUnaryPlus:
    case OperatorType::kUnaryMinus:
      return 4;
    case OperatorType::kPow:
      return 3;
    case OperatorType::kMul:
    case OperatorType::kDiv:
    case OperatorType::kMod:
      return 2;
    case OperatorType::kAdd:
    case OperatorType::kSub:
      return 1;
  }
  return 0;
}

bool IsRightAssociative(OperatorType op) {
  return op == OperatorType::kPow || op == OperatorType::kUnaryPlus ||
         op == OperatorType::kUnaryMinus;
}

}  // namespace

ParseResult Parser::ToRpn(const std::vector<Token>& tokens) const {
  ParseResult result;
  std::vector<Token> op_stack;
  bool expect_operand = true;
  bool pending_function = false;

  for (const Token& token : tokens) {
    if (pending_function && token.type != TokenType::kLParen) {
      result.error = CalcError::kInvalidSyntax;
      return result;
    }

    switch (token.type) {
      case TokenType::kNumber:
      case TokenType::kVariable: {
        if (!expect_operand) {
          result.error = CalcError::kInvalidSyntax;
          return result;
        }
        result.rpn.push_back(token);
        expect_operand = false;
        break;
      }
      case TokenType::kFunction: {
        if (!expect_operand) {
          result.error = CalcError::kInvalidSyntax;
          return result;
        }
        op_stack.push_back(token);
        pending_function = true;
        break;
      }
      case TokenType::kLParen: {
        if (!expect_operand) {
          result.error = CalcError::kInvalidSyntax;
          return result;
        }
        op_stack.push_back(token);
        pending_function = false;
        expect_operand = true;
        break;
      }
      case TokenType::kRParen: {
        if (expect_operand) {
          result.error = CalcError::kInvalidSyntax;
          return result;
        }
        while (!op_stack.empty() &&
               op_stack.back().type != TokenType::kLParen) {
          result.rpn.push_back(op_stack.back());
          op_stack.pop_back();
        }
        if (op_stack.empty()) {
          result.error = CalcError::kMismatchedParens;
          return result;
        }
        op_stack.pop_back();  // discard LParen
        if (!op_stack.empty() && op_stack.back().type == TokenType::kFunction) {
          result.rpn.push_back(op_stack.back());
          op_stack.pop_back();
        }
        expect_operand = false;
        break;
      }
      case TokenType::kOperator: {
        if (expect_operand && token.op != OperatorType::kUnaryPlus &&
            token.op != OperatorType::kUnaryMinus) {
          result.error = CalcError::kInvalidSyntax;
          return result;
        }
        if (!expect_operand && (token.op == OperatorType::kUnaryPlus ||
                                token.op == OperatorType::kUnaryMinus)) {
          result.error = CalcError::kInvalidSyntax;
          return result;
        }
        const int prec = Precedence(token.op);
        while (!op_stack.empty() &&
               op_stack.back().type == TokenType::kOperator) {
          const int top_prec = Precedence(op_stack.back().op);
          if (top_prec > prec ||
              (top_prec == prec && !IsRightAssociative(token.op))) {
            result.rpn.push_back(op_stack.back());
            op_stack.pop_back();
          } else {
            break;
          }
        }
        op_stack.push_back(token);
        expect_operand = true;
        break;
      }
    }
  }

  if (pending_function || expect_operand) {
    result.error = CalcError::kInvalidSyntax;
    return result;
  }

  while (!op_stack.empty()) {
    if (op_stack.back().type == TokenType::kLParen) {
      result.error = CalcError::kMismatchedParens;
      return result;
    }
    result.rpn.push_back(op_stack.back());
    op_stack.pop_back();
  }

  return result;
}

}  // namespace s21
