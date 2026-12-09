#ifndef SRC_MODEL_CALC_MODEL_H_
#define SRC_MODEL_CALC_MODEL_H_

#include <string>

#include "calc_error.h"

namespace s21 {

struct CalcResult {
  double value = 0.0;
  CalcError error = CalcError::kOk;
  bool Ok() const { return error == CalcError::kOk; }
};

// Parses and evaluates a bracketed infix expression, optionally
// substituting the variable x. No exceptions cross this API.
class CalcModel {
 public:
  CalcResult Calculate(const std::string& expression, double x = 0.0) const;
};

}  // namespace s21

#endif  // SRC_MODEL_CALC_MODEL_H_
