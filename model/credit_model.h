#ifndef SRC_MODEL_CREDIT_MODEL_H_
#define SRC_MODEL_CREDIT_MODEL_H_

#include <vector>

#include "calc_error.h"

namespace s21 {

enum class CreditType {
  kAnnuity,
  kDifferentiated,
};

struct CreditInput {
  double amount = 0.0;
  int term_months = 0;
  double annual_rate_percent = 0.0;
  CreditType type = CreditType::kAnnuity;
};

struct CreditResult {
  std::vector<double> monthly_payments;
  double overpayment = 0.0;
  double total_payment = 0.0;
  CalcError error = CalcError::kOk;
  bool Ok() const { return error == CalcError::kOk; }
};

// Computes a monthly payment schedule for a loan under annuity (equal
// payments) or differentiated (equal principal, declining interest) terms.
class CreditModel {
 public:
  CreditResult Calculate(const CreditInput& input) const;
};

}  // namespace s21

#endif  // SRC_MODEL_CREDIT_MODEL_H_
