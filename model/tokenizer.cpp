#include "tokenizer.h"

#include <cctype>
#include <cstdlib>
#include <optional>
#include <unordered_map>

namespace s21 {

namespace {

const std::unordered_map<std::string, FunctionType>& FunctionNames() {
  static const std::unordered_map<std::string, FunctionType> kFunctions = {
      {"sin", FunctionType::kSin},   {"cos", FunctionType::kCos},
      {"tan", FunctionType::kTan},   {"asin", FunctionType::kAsin},
      {"acos", FunctionType::kAcos}, {"atan", FunctionType::kAtan},
      {"sqrt", FunctionType::kSqrt}, {"ln", FunctionType::kLn},
      {"log", FunctionType::kLog},
  };
  return kFunctions;
}

bool PrevAllowsUnary(const std::vector<Token>& tokens) {
  if (tokens.empty()) return true;
  const Token& prev = tokens.back();
  if (prev.type == TokenType::kLParen) return true;
  if (prev.type == TokenType::kOperator) return true;
  return false;
}

}  // namespace

TokenizeResult Tokenizer::Tokenize(const std::string& expression) const {
  TokenizeResult result;
  if (expression.size() > kMaxExpressionLength) {
    result.error = CalcError::kTooLong;
    return result;
  }

  std::size_t i = 0;
  const std::size_t n = expression.size();
  while (i < n) {
    const char c = expression[i];
    if (std::isspace(static_cast<unsigned char>(c))) {
      ++i;
      continue;
    }

    if (std::isdigit(static_cast<unsigned char>(c)) || c == '.') {
      std::size_t start = i;
      bool seen_dot = false;
      while (i < n &&
             (std::isdigit(static_cast<unsigned char>(expression[i])) ||
              expression[i] == '.')) {
        if (expression[i] == '.') {
          if (seen_dot) break;
          seen_dot = true;
        }
        ++i;
      }
      if (i < n && (expression[i] == 'e' || expression[i] == 'E')) {
        std::size_t look = i + 1;
        if (look < n && (expression[look] == '+' || expression[look] == '-')) {
          ++look;
        }
        if (look < n &&
            std::isdigit(static_cast<unsigned char>(expression[look]))) {
          i = look;
          while (i < n &&
                 std::isdigit(static_cast<unsigned char>(expression[i])))
            ++i;
        }
      }
      const std::string number_text = expression.substr(start, i - start);
      char* end_ptr = nullptr;
      const double value = std::strtod(number_text.c_str(), &end_ptr);
      if (end_ptr != number_text.c_str() + number_text.size()) {
        result.error = CalcError::kUnknownToken;
        return result;
      }
      Token token;
      token.type = TokenType::kNumber;
      token.number = value;
      result.tokens.push_back(token);
      continue;
    }

    if (std::isalpha(static_cast<unsigned char>(c))) {
      std::size_t start = i;
      while (i < n && std::isalpha(static_cast<unsigned char>(expression[i])))
        ++i;
      std::string word = expression.substr(start, i - start);
      for (char& ch : word)
        ch = static_cast<char>(std::tolower(static_cast<unsigned char>(ch)));

      if (word == "x") {
        Token token;
        token.type = TokenType::kVariable;
        result.tokens.push_back(token);
        continue;
      }
      if (word == "mod") {
        Token token;
        token.type = TokenType::kOperator;
        token.op = OperatorType::kMod;
        result.tokens.push_back(token);
        continue;
      }
      const auto& functions = FunctionNames();
      const auto found = functions.find(word);
      if (found != functions.end()) {
        Token token;
        token.type = TokenType::kFunction;
        token.func = found->second;
        result.tokens.push_back(token);
        continue;
      }
      result.error = CalcError::kUnknownToken;
      return result;
    }

    if (c == '(') {
      Token token;
      token.type = TokenType::kLParen;
      result.tokens.push_back(token);
      ++i;
      continue;
    }
    if (c == ')') {
      Token token;
      token.type = TokenType::kRParen;
      result.tokens.push_back(token);
      ++i;
      continue;
    }

    if (c == '+' || c == '-' || c == '*' || c == '/' || c == '^') {
      Token token;
      token.type = TokenType::kOperator;
      const bool unary_context =
          (c == '+' || c == '-') && PrevAllowsUnary(result.tokens);
      switch (c) {
        case '+':
          token.op =
              unary_context ? OperatorType::kUnaryPlus : OperatorType::kAdd;
          break;
        case '-':
          token.op =
              unary_context ? OperatorType::kUnaryMinus : OperatorType::kSub;
          break;
        case '*':
          token.op = OperatorType::kMul;
          break;
        case '/':
          token.op = OperatorType::kDiv;
          break;
        case '^':
          token.op = OperatorType::kPow;
          break;
      }
      result.tokens.push_back(token);
      ++i;
      continue;
    }

    result.error = CalcError::kUnknownToken;
    return result;
  }

  if (result.tokens.empty()) {
    result.error = CalcError::kEmptyExpression;
  }
  return result;
}

}  // namespace s21
