#include "deposit_model.h"

#include <algorithm>

namespace s21 {

namespace {

bool InputIsValid(const DepositInput& input) {
  if (input.amount <= 0.0) return false;
  if (input.term_months <= 0) return false;
  if (input.annual_rate_percent < 0.0) return false;
  if (input.tax_rate_percent < 0.0) return false;
  if (input.periodicity_months <= 0 ||
      input.periodicity_months > input.term_months)
    return false;
  for (const CashFlow& flow : input.replenishments) {
    if (flow.month < 1 || flow.month > input.term_months || flow.amount <= 0.0)
      return false;
  }
  for (const CashFlow& flow : input.withdrawals) {
    if (flow.month < 1 || flow.month > input.term_months || flow.amount <= 0.0)
      return false;
  }
  return true;
}

double SumForMonth(const std::vector<CashFlow>& flows, int month) {
  double total = 0.0;
  for (const CashFlow& flow : flows) {
    if (flow.month == month) total += flow.amount;
  }
  return total;
}

}  // namespace

DepositResult DepositModel::Calculate(const DepositInput& input) const {
  DepositResult result;
  if (!InputIsValid(input)) {
    result.error = CalcError::kInvalidInput;
    return result;
  }

  const double monthly_rate = input.annual_rate_percent / 100.0 / 12.0;
  double balance = input.amount;
  double period_interest = 0.0;

  for (int month = 1; month <= input.term_months; ++month) {
    balance += SumForMonth(input.replenishments, month);
    balance -= SumForMonth(input.withdrawals, month);
    if (balance < 0.0) {
      result.error = CalcError::kInvalidInput;
      return result;
    }

    const double monthly_interest = balance * monthly_rate;
    period_interest += monthly_interest;
    result.accrued_interest += monthly_interest;

    const bool period_end =
        (month % input.periodicity_months == 0) || month == input.term_months;
    if (period_end) {
      if (input.capitalization) balance += period_interest;
      period_interest = 0.0;
    }
  }

  result.tax_amount = result.accrued_interest * input.tax_rate_percent / 100.0;
  result.final_amount = balance;
  return result;
}

}  // namespace s21
