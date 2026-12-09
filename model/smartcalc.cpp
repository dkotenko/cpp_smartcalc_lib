#include "smartcalc.h"

#include <algorithm>
#include <cstdlib>
#include <new>

namespace {

smartcalc_error ToCError(s21::CalcError error) {
  return static_cast<smartcalc_error>(error);
}

}  // namespace

extern "C" {

smartcalc_calc_result smartcalc_calculate(const char* expression, double x) {
  smartcalc_calc_result result{0.0, SMARTCALC_ERROR_INVALID_INPUT};
  if (expression == nullptr) return result;

  const s21::CalcResult evaluated = s21::CalcModel().Calculate(expression, x);
  result.value = evaluated.value;
  result.error = ToCError(evaluated.error);
  return result;
}

const char* smartcalc_error_message(smartcalc_error error) {
  if (error == SMARTCALC_ERROR_OUT_OF_MEMORY) return "Out of memory";
  return s21::CalcErrorMessage(static_cast<s21::CalcError>(error));
}

smartcalc_error smartcalc_credit_calculate(const smartcalc_credit_input* input,
                                           smartcalc_credit_result* result) {
  if (result == nullptr) return SMARTCALC_ERROR_INVALID_INPUT;

  *result = smartcalc_credit_result{};
  result->error = SMARTCALC_ERROR_INVALID_INPUT;
  if (input == nullptr) return result->error;

  try {
    s21::CreditInput credit_input;
    credit_input.amount = input->amount;
    credit_input.term_months = input->term_months;
    credit_input.annual_rate_percent = input->annual_rate_percent;
    credit_input.type =
        input->type == SMARTCALC_CREDIT_DIFFERENTIATED
            ? s21::CreditType::kDifferentiated
            : s21::CreditType::kAnnuity;

    const s21::CreditResult calculated =
        s21::CreditModel().Calculate(credit_input);
    result->overpayment = calculated.overpayment;
    result->total_payment = calculated.total_payment;
    result->error = ToCError(calculated.error);

    if (!calculated.monthly_payments.empty()) {
      const size_t count = calculated.monthly_payments.size();
      double* payments =
          static_cast<double*>(std::malloc(count * sizeof(double)));
      if (payments == nullptr) {
        result->error = SMARTCALC_ERROR_OUT_OF_MEMORY;
        return result->error;
      }
      std::copy(calculated.monthly_payments.begin(),
                calculated.monthly_payments.end(), payments);
      result->monthly_payments = payments;
      result->monthly_payments_count = count;
    }
  } catch (const std::bad_alloc&) {
    result->error = SMARTCALC_ERROR_OUT_OF_MEMORY;
  } catch (...) {
    result->error = SMARTCALC_ERROR_INVALID_INPUT;
  }

  return result->error;
}

void smartcalc_credit_result_free(smartcalc_credit_result* result) {
  if (result == nullptr) return;
  std::free(result->monthly_payments);
  *result = smartcalc_credit_result{};
}

smartcalc_error smartcalc_deposit_calculate(
    const smartcalc_deposit_input* input, smartcalc_deposit_result* result) {
  if (result == nullptr) return SMARTCALC_ERROR_INVALID_INPUT;

  *result = smartcalc_deposit_result{};
  result->error = SMARTCALC_ERROR_INVALID_INPUT;
  if (input == nullptr) return result->error;
  if ((input->replenishments_count > 0 && input->replenishments == nullptr) ||
      (input->withdrawals_count > 0 && input->withdrawals == nullptr)) {
    return result->error;
  }

  try {
    s21::DepositInput deposit_input;
    deposit_input.amount = input->amount;
    deposit_input.term_months = input->term_months;
    deposit_input.annual_rate_percent = input->annual_rate_percent;
    deposit_input.tax_rate_percent = input->tax_rate_percent;
    deposit_input.periodicity_months = input->periodicity_months;
    deposit_input.capitalization = input->capitalization != 0;

    deposit_input.replenishments.reserve(input->replenishments_count);
    for (size_t i = 0; i < input->replenishments_count; ++i) {
      deposit_input.replenishments.push_back(
          s21::CashFlow{input->replenishments[i].month,
                        input->replenishments[i].amount});
    }
    deposit_input.withdrawals.reserve(input->withdrawals_count);
    for (size_t i = 0; i < input->withdrawals_count; ++i) {
      deposit_input.withdrawals.push_back(
          s21::CashFlow{input->withdrawals[i].month,
                        input->withdrawals[i].amount});
    }

    const s21::DepositResult calculated =
        s21::DepositModel().Calculate(deposit_input);
    result->accrued_interest = calculated.accrued_interest;
    result->tax_amount = calculated.tax_amount;
    result->final_amount = calculated.final_amount;
    result->error = ToCError(calculated.error);
  } catch (const std::bad_alloc&) {
    result->error = SMARTCALC_ERROR_OUT_OF_MEMORY;
  } catch (...) {
    result->error = SMARTCALC_ERROR_INVALID_INPUT;
  }

  return result->error;
}

smartcalc_error smartcalc_graph_generate(const char* expression, double x_min,
                                         double x_max, double y_min,
                                         double y_max, int sample_count,
                                         smartcalc_graph_result* result) {
  if (result == nullptr) return SMARTCALC_ERROR_INVALID_INPUT;

  *result = smartcalc_graph_result{};
  result->error = SMARTCALC_ERROR_INVALID_INPUT;
  if (expression == nullptr) return result->error;

  try {
    const s21::GraphResult calculated = s21::GraphModel().Generate(
        expression, x_min, x_max, y_min, y_max, sample_count);
    result->error = ToCError(calculated.error);

    if (!calculated.points.empty()) {
      const size_t count = calculated.points.size();
      smartcalc_graph_point* points = static_cast<smartcalc_graph_point*>(
          std::malloc(count * sizeof(smartcalc_graph_point)));
      if (points == nullptr) {
        result->error = SMARTCALC_ERROR_OUT_OF_MEMORY;
        return result->error;
      }
      for (size_t i = 0; i < count; ++i) {
        points[i].x = calculated.points[i].x;
        points[i].y = calculated.points[i].y;
      }
      result->points = points;
      result->points_count = count;
    }
  } catch (const std::bad_alloc&) {
    result->error = SMARTCALC_ERROR_OUT_OF_MEMORY;
  } catch (...) {
    result->error = SMARTCALC_ERROR_INVALID_INPUT;
  }

  return result->error;
}

void smartcalc_graph_result_free(smartcalc_graph_result* result) {
  if (result == nullptr) return;
  std::free(result->points);
  *result = smartcalc_graph_result{};
}

}  // extern "C"
