#ifndef SRC_MODEL_CALC_ERROR_H_
#define SRC_MODEL_CALC_ERROR_H_

namespace s21 {

enum class CalcError {
  kOk = 0,
  kEmptyExpression,
  kTooLong,
  kUnknownToken,
  kMismatchedParens,
  kInvalidSyntax,
  kDivisionByZero,
  kDomainError,
  kInvalidInput,
};

inline const char* CalcErrorMessage(CalcError error) {
  switch (error) {
    case CalcError::kOk:
      return "OK";
    case CalcError::kEmptyExpression:
      return "Expression is empty";
    case CalcError::kTooLong:
      return "Expression exceeds 255 characters";
    case CalcError::kUnknownToken:
      return "Unknown token in expression";
    case CalcError::kMismatchedParens:
      return "Mismatched parentheses";
    case CalcError::kInvalidSyntax:
      return "Invalid expression syntax";
    case CalcError::kDivisionByZero:
      return "Division by zero";
    case CalcError::kDomainError:
      return "Value outside function domain";
    case CalcError::kInvalidInput:
      return "Invalid input value";
  }
  return "Unknown error";
}

}  // namespace s21

#endif  // SRC_MODEL_CALC_ERROR_H_
