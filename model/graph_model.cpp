#include "graph_model.h"

#include <algorithm>
#include <cmath>

namespace s21 {

namespace {

bool IsStructuralError(CalcError error) {
  switch (error) {
    case CalcError::kEmptyExpression:
    case CalcError::kTooLong:
    case CalcError::kUnknownToken:
    case CalcError::kMismatchedParens:
    case CalcError::kInvalidSyntax:
      return true;
    default:
      return false;
  }
}

}  // namespace

GraphResult GraphModel::Generate(const std::string& expression, double x_min,
                                 double x_max, double y_min, double y_max,
                                 int sample_count) const {
  GraphResult result;
  if (sample_count < 2) {
    result.error = CalcError::kInvalidSyntax;
    return result;
  }

  x_min = std::clamp(x_min, -kDomainLimit, kDomainLimit);
  x_max = std::clamp(x_max, -kDomainLimit, kDomainLimit);
  y_min = std::clamp(y_min, -kDomainLimit, kDomainLimit);
  y_max = std::clamp(y_max, -kDomainLimit, kDomainLimit);
  if (x_min >= x_max || y_min >= y_max) {
    result.error = CalcError::kInvalidSyntax;
    return result;
  }

  const CalcResult probe = calc_model_.Calculate(expression, x_min);
  if (IsStructuralError(probe.error)) {
    result.error = probe.error;
    return result;
  }

  const double step = (x_max - x_min) / static_cast<double>(sample_count - 1);
  result.points.reserve(static_cast<std::size_t>(sample_count));
  for (int i = 0; i < sample_count; ++i) {
    const double x = x_min + step * static_cast<double>(i);
    const CalcResult sample = calc_model_.Calculate(expression, x);
    if (!sample.Ok() || std::isnan(sample.value) || std::isinf(sample.value))
      continue;
    if (sample.value < y_min || sample.value > y_max) continue;
    result.points.push_back({x, sample.value});
  }
  return result;
}

}  // namespace s21
