#include "credit_model.h"

#include <cmath>

namespace s21 {

namespace {

CreditResult CalculateAnnuity(const CreditInput& input, double monthly_rate) {
  CreditResult result;
  double payment;
  if (monthly_rate == 0.0) {
    payment = input.amount / input.term_months;
  } else {
    const double factor = std::pow(1.0 + monthly_rate, input.term_months);
    payment = input.amount * monthly_rate * factor / (factor - 1.0);
  }
  result.monthly_payments.assign(input.term_months, payment);
  result.total_payment = payment * input.term_months;
  result.overpayment = result.total_payment - input.amount;
  return result;
}

CreditResult CalculateDifferentiated(const CreditInput& input,
                                     double monthly_rate) {
  CreditResult result;
  result.monthly_payments.reserve(input.term_months);
  const double principal_payment = input.amount / input.term_months;
  double balance = input.amount;
  double total = 0.0;
  for (int month = 0; month < input.term_months; ++month) {
    const double interest = balance * monthly_rate;
    const double payment = principal_payment + interest;
    result.monthly_payments.push_back(payment);
    total += payment;
    balance -= principal_payment;
  }
  result.total_payment = total;
  result.overpayment = total - input.amount;
  return result;
}

}  // namespace

CreditResult CreditModel::Calculate(const CreditInput& input) const {
  if (input.amount <= 0.0 || input.term_months <= 0 ||
      input.annual_rate_percent < 0.0) {
    return {{}, 0.0, 0.0, CalcError::kInvalidInput};
  }

  const double monthly_rate = input.annual_rate_percent / 100.0 / 12.0;
  return input.type == CreditType::kAnnuity
             ? CalculateAnnuity(input, monthly_rate)
             : CalculateDifferentiated(input, monthly_rate);
}

}  // namespace s21
