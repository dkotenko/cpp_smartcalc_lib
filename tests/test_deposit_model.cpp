#include <gtest/gtest.h>

#include "deposit_model.h"

using s21::CalcError;
using s21::CashFlow;
using s21::DepositInput;
using s21::DepositModel;

namespace {
constexpr double kEps = 1e-6;
}

TEST(DepositModel, NoCapitalizationAccruesButDoesNotCompound) {
  // 10000 at 12%/yr (1%/mo), 3 months, monthly payout, no capitalization.
  // Each month interest = 10000*0.01 = 100 -> total 300, balance unchanged.
  DepositInput input;
  input.amount = 10000.0;
  input.term_months = 3;
  input.annual_rate_percent = 12.0;
  input.tax_rate_percent = 0.0;
  input.periodicity_months = 1;
  input.capitalization = false;
  auto r = DepositModel().Calculate(input);
  ASSERT_TRUE(r.Ok());
  EXPECT_NEAR(r.accrued_interest, 300.0, kEps);
  EXPECT_NEAR(r.tax_amount, 0.0, kEps);
  EXPECT_NEAR(r.final_amount, 10000.0, kEps);
}

TEST(DepositModel, CapitalizationCompoundsMonthly) {
  // 10000 at 12%/yr (1%/mo), 3 months, monthly capitalization.
  // m1: 10000 -> +100 -> 10100
  // m2: 10100 -> +101 -> 10201
  // m3: 10201 -> +102.01 -> 10303.01
  DepositInput input;
  input.amount = 10000.0;
  input.term_months = 3;
  input.annual_rate_percent = 12.0;
  input.periodicity_months = 1;
  input.capitalization = true;
  auto r = DepositModel().Calculate(input);
  ASSERT_TRUE(r.Ok());
  EXPECT_NEAR(r.accrued_interest, 303.01, kEps);
  EXPECT_NEAR(r.final_amount, 10303.01, kEps);
}

TEST(DepositModel, TaxAppliedToAccruedInterest) {
  DepositInput input;
  input.amount = 10000.0;
  input.term_months = 3;
  input.annual_rate_percent = 12.0;
  input.tax_rate_percent = 13.0;
  input.periodicity_months = 1;
  input.capitalization = false;
  auto r = DepositModel().Calculate(input);
  ASSERT_TRUE(r.Ok());
  EXPECT_NEAR(r.accrued_interest, 300.0, kEps);
  EXPECT_NEAR(r.tax_amount, 39.0, kEps);
}

TEST(DepositModel, ReplenishmentIncreasesBalance) {
  // 10000 at 12%/yr, 2 months, no capitalization, +5000 replenishment in
  // month 2. m1: balance 10000, interest 100. m2: balance 15000 (after
  // replenishment), interest 150.
  DepositInput input;
  input.amount = 10000.0;
  input.term_months = 2;
  input.annual_rate_percent = 12.0;
  input.periodicity_months = 1;
  input.capitalization = false;
  input.replenishments = {CashFlow{2, 5000.0}};
  auto r = DepositModel().Calculate(input);
  ASSERT_TRUE(r.Ok());
  EXPECT_NEAR(r.accrued_interest, 250.0, kEps);
  EXPECT_NEAR(r.final_amount, 15000.0, kEps);
}

TEST(DepositModel, WithdrawalDecreasesBalance) {
  // 10000 at 12%/yr, 2 months, no capitalization, -3000 withdrawal in month 2.
  // m1: balance 10000, interest 100.
  // m2: balance 7000 (after withdrawal), interest 70.
  DepositInput input;
  input.amount = 10000.0;
  input.term_months = 2;
  input.annual_rate_percent = 12.0;
  input.periodicity_months = 1;
  input.capitalization = false;
  input.withdrawals = {CashFlow{2, 3000.0}};
  auto r = DepositModel().Calculate(input);
  ASSERT_TRUE(r.Ok());
  EXPECT_NEAR(r.accrued_interest, 170.0, kEps);
  EXPECT_NEAR(r.final_amount, 7000.0, kEps);
}

TEST(DepositModel, WithdrawalExceedingBalanceIsError) {
  DepositInput input;
  input.amount = 1000.0;
  input.term_months = 1;
  input.annual_rate_percent = 12.0;
  input.periodicity_months = 1;
  input.withdrawals = {CashFlow{1, 2000.0}};
  auto r = DepositModel().Calculate(input);
  EXPECT_EQ(r.error, CalcError::kInvalidInput);
}

TEST(DepositModel, InvalidAmountIsError) {
  DepositInput input;
  input.amount = -1.0;
  input.term_months = 12;
  input.annual_rate_percent = 5.0;
  input.periodicity_months = 1;
  auto r = DepositModel().Calculate(input);
  EXPECT_EQ(r.error, CalcError::kInvalidInput);
}

TEST(DepositModel, PeriodicityLargerThanTermIsError) {
  DepositInput input;
  input.amount = 1000.0;
  input.term_months = 3;
  input.annual_rate_percent = 5.0;
  input.periodicity_months = 6;
  auto r = DepositModel().Calculate(input);
  EXPECT_EQ(r.error, CalcError::kInvalidInput);
}

TEST(DepositModel, QuarterlyPeriodicityCapitalizesEveryThreeMonths) {
  // 12000 at 12%/yr (1%/mo), 3 months, quarterly capitalization.
  // Interest accrues monthly on the same starting balance (not yet
  // capitalized) until month 3, when the accumulated period interest
  // capitalizes at once.
  // m1: 12000*0.01=120, m2: 12000*0.01=120, m3: 12000*0.01=120
  // period total = 360, capitalized at month 3 -> balance 12360.
  DepositInput input;
  input.amount = 12000.0;
  input.term_months = 3;
  input.annual_rate_percent = 12.0;
  input.periodicity_months = 3;
  input.capitalization = true;
  auto r = DepositModel().Calculate(input);
  ASSERT_TRUE(r.Ok());
  EXPECT_NEAR(r.accrued_interest, 360.0, kEps);
  EXPECT_NEAR(r.final_amount, 12360.0, kEps);
}
