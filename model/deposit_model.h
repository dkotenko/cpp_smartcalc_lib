#ifndef SRC_MODEL_DEPOSIT_MODEL_H_
#define SRC_MODEL_DEPOSIT_MODEL_H_

#include <vector>

#include "calc_error.h"

namespace s21 {

// A one-off balance change scheduled for a given month (1-indexed).
struct CashFlow {
  int month = 0;
  double amount = 0.0;
};

struct DepositInput {
  double amount = 0.0;
  int term_months = 0;
  double annual_rate_percent = 0.0;
  double tax_rate_percent = 0.0;
  int periodicity_months = 1;
  bool capitalization = true;
  std::vector<CashFlow> replenishments;
  std::vector<CashFlow> withdrawals;
};

struct DepositResult {
  double accrued_interest = 0.0;
  double tax_amount = 0.0;
  double final_amount = 0.0;
  CalcError error = CalcError::kOk;
  bool Ok() const { return error == CalcError::kOk; }
};

// Simulates a deposit month by month: interest accrues on the current
// balance, is paid out (or capitalized into the balance) every
// `periodicity_months`, and replenishments/withdrawals apply at the start
// of their scheduled month.
class DepositModel {
 public:
  DepositResult Calculate(const DepositInput& input) const;
};

}  // namespace s21

#endif  // SRC_MODEL_DEPOSIT_MODEL_H_
