#ifndef SRC_MODEL_EVALUATOR_H_
#define SRC_MODEL_EVALUATOR_H_

#include <vector>

#include "calc_error.h"
#include "token.h"

namespace s21 {

struct EvalResult {
  double value = 0.0;
  CalcError error = CalcError::kOk;
};

class Evaluator {
 public:
  EvalResult Evaluate(const std::vector<Token>& rpn, double x) const;
};

}  // namespace s21

#endif  // SRC_MODEL_EVALUATOR_H_
