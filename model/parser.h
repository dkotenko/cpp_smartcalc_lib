#ifndef SRC_MODEL_PARSER_H_
#define SRC_MODEL_PARSER_H_

#include <vector>

#include "calc_error.h"
#include "token.h"

namespace s21 {

struct ParseResult {
  std::vector<Token> rpn;
  CalcError error = CalcError::kOk;
};

// Shunting-yard: converts an infix token stream into RPN, validating syntax.
class Parser {
 public:
  ParseResult ToRpn(const std::vector<Token>& tokens) const;
};

}  // namespace s21

#endif  // SRC_MODEL_PARSER_H_
