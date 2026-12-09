#include "calc_model.h"

#include "evaluator.h"
#include "parser.h"
#include "tokenizer.h"

namespace s21 {

CalcResult CalcModel::Calculate(const std::string& expression, double x) const {
  const TokenizeResult tokenized = Tokenizer().Tokenize(expression);
  if (tokenized.error != CalcError::kOk) return {0.0, tokenized.error};

  const ParseResult parsed = Parser().ToRpn(tokenized.tokens);
  if (parsed.error != CalcError::kOk) return {0.0, parsed.error};

  const EvalResult evaluated = Evaluator().Evaluate(parsed.rpn, x);
  return {evaluated.value, evaluated.error};
}

}  // namespace s21
