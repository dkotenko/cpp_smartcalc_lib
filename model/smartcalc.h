#ifndef SRC_MODEL_SMARTCALC_H_
#define SRC_MODEL_SMARTCALC_H_

#include <stddef.h>

#ifdef __cplusplus
#include "calc_error.h"
#include "calc_model.h"
#include "credit_model.h"
#include "deposit_model.h"
#include "evaluator.h"
#include "graph_model.h"
#include "parser.h"
#include "token.h"
#include "tokenizer.h"

extern "C" {
#endif

// C-compatible facade over the SmartCalc model classes. The enum values match
// s21::CalcError so the wrapper can translate results without reordering.
typedef enum smartcalc_error {
  SMARTCALC_OK = 0,
  SMARTCALC_ERROR_EMPTY_EXPRESSION = 1,
  SMARTCALC_ERROR_TOO_LONG = 2,
  SMARTCALC_ERROR_UNKNOWN_TOKEN = 3,
  SMARTCALC_ERROR_MISMATCHED_PARENS = 4,
  SMARTCALC_ERROR_INVALID_SYNTAX = 5,
  SMARTCALC_ERROR_DIVISION_BY_ZERO = 6,
  SMARTCALC_ERROR_DOMAIN = 7,
  SMARTCALC_ERROR_INVALID_INPUT = 8,
  SMARTCALC_ERROR_OUT_OF_MEMORY = 9
} smartcalc_error;

typedef struct smartcalc_calc_result {
  double value;
  smartcalc_error error;
} smartcalc_calc_result;

// Parses and evaluates an infix expression. x replaces the variable x.
smartcalc_calc_result smartcalc_calculate(const char* expression, double x);

// Human-readable description of an error code. The returned string is static.
const char* smartcalc_error_message(smartcalc_error error);

typedef enum smartcalc_credit_type {
  SMARTCALC_CREDIT_ANNUITY = 0,
  SMARTCALC_CREDIT_DIFFERENTIATED = 1
} smartcalc_credit_type;

typedef struct smartcalc_credit_input {
  double amount;
  int term_months;
  double annual_rate_percent;
  smartcalc_credit_type type;
} smartcalc_credit_input;

typedef struct smartcalc_credit_result {
  double* monthly_payments;
  size_t monthly_payments_count;
  double overpayment;
  double total_payment;
  smartcalc_error error;
} smartcalc_credit_result;

// Calculates a credit schedule. On success monthly_payments is allocated and
// must be released with smartcalc_credit_result_free.
smartcalc_error smartcalc_credit_calculate(
    const smartcalc_credit_input* input, smartcalc_credit_result* result);

void smartcalc_credit_result_free(smartcalc_credit_result* result);

typedef struct smartcalc_cash_flow {
  int month;
  double amount;
} smartcalc_cash_flow;

typedef struct smartcalc_deposit_input {
  double amount;
  int term_months;
  double annual_rate_percent;
  double tax_rate_percent;
  int periodicity_months;
  int capitalization;
  const smartcalc_cash_flow* replenishments;
  size_t replenishments_count;
  const smartcalc_cash_flow* withdrawals;
  size_t withdrawals_count;
} smartcalc_deposit_input;

typedef struct smartcalc_deposit_result {
  double accrued_interest;
  double tax_amount;
  double final_amount;
  smartcalc_error error;
} smartcalc_deposit_result;

smartcalc_error smartcalc_deposit_calculate(
    const smartcalc_deposit_input* input, smartcalc_deposit_result* result);

typedef struct smartcalc_graph_point {
  double x;
  double y;
} smartcalc_graph_point;

typedef struct smartcalc_graph_result {
  smartcalc_graph_point* points;
  size_t points_count;
  smartcalc_error error;
} smartcalc_graph_result;

// Samples y = f(x) over the given range. On success points is allocated and
// must be released with smartcalc_graph_result_free.
smartcalc_error smartcalc_graph_generate(const char* expression, double x_min,
                                         double x_max, double y_min,
                                         double y_max, int sample_count,
                                         smartcalc_graph_result* result);

void smartcalc_graph_result_free(smartcalc_graph_result* result);

#ifdef __cplusplus
}  // extern "C"
#endif

#endif  // SRC_MODEL_SMARTCALC_H_
