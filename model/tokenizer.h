#ifndef SRC_MODEL_TOKENIZER_H_
#define SRC_MODEL_TOKENIZER_H_

#include <string>
#include <vector>

#include "calc_error.h"
#include "token.h"

namespace s21 {

struct TokenizeResult {
  std::vector<Token> tokens;
  CalcError error = CalcError::kOk;
};

class Tokenizer {
 public:
  static constexpr std::size_t kMaxExpressionLength = 255;

  TokenizeResult Tokenize(const std::string& expression) const;
};

}  // namespace s21

#endif  // SRC_MODEL_TOKENIZER_H_
