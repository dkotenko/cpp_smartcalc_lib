#ifndef SRC_MODEL_GRAPH_MODEL_H_
#define SRC_MODEL_GRAPH_MODEL_H_

#include <string>
#include <vector>

#include "calc_error.h"
#include "calc_model.h"

namespace s21 {

struct GraphPoint {
  double x = 0.0;
  double y = 0.0;
};

struct GraphResult {
  std::vector<GraphPoint> points;
  CalcError error = CalcError::kOk;
};

// Samples y = f(x) over [x_min, x_max], dropping points whose y falls
// outside [y_min, y_max] or is undefined (domain errors, asymptotes).
class GraphModel {
 public:
  static constexpr double kDomainLimit = 1e6;

  GraphResult Generate(const std::string& expression, double x_min,
                       double x_max, double y_min, double y_max,
                       int sample_count) const;

 private:
  CalcModel calc_model_;
};

}  // namespace s21

#endif  // SRC_MODEL_GRAPH_MODEL_H_
