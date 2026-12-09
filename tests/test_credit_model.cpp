#include <gtest/gtest.h>

#include "credit_model.h"

using s21::CalcError;
using s21::CreditInput;
using s21::CreditModel;
using s21::CreditType;

namespace {
constexpr double kEps = 1e-6;
}

TEST(CreditModel, AnnuityZeroRateIsFlatPayment) {
  CreditInput input{12000.0, 12, 0.0, CreditType::kAnnuity};
  auto r = CreditModel().Calculate(input);
  ASSERT_TRUE(r.Ok());
  ASSERT_EQ(r.monthly_payments.size(), 12u);
  for (double payment : r.monthly_payments) EXPECT_NEAR(payment, 1000.0, kEps);
  EXPECT_NEAR(r.total_payment, 12000.0, kEps);
  EXPECT_NEAR(r.overpayment, 0.0, kEps);
}

TEST(CreditModel, DifferentiatedZeroRateIsFlatPayment) {
  CreditInput input{12000.0, 12, 0.0, CreditType::kDifferentiated};
  auto r = CreditModel().Calculate(input);
  ASSERT_TRUE(r.Ok());
  for (double payment : r.monthly_payments) EXPECT_NEAR(payment, 1000.0, kEps);
  EXPECT_NEAR(r.total_payment, 12000.0, kEps);
  EXPECT_NEAR(r.overpayment, 0.0, kEps);
}

TEST(CreditModel, DifferentiatedHandComputed) {
  // amount=1000, 2 months, 24%/yr -> 2%/month.
  // Month1: principal 500 + interest 1000*0.02=20 -> 520, balance 500.
  // Month2: principal 500 + interest 500*0.02=10 -> 510, balance 0.
  CreditInput input{1000.0, 2, 24.0, CreditType::kDifferentiated};
  auto r = CreditModel().Calculate(input);
  ASSERT_TRUE(r.Ok());
  ASSERT_EQ(r.monthly_payments.size(), 2u);
  EXPECT_NEAR(r.monthly_payments[0], 520.0, kEps);
  EXPECT_NEAR(r.monthly_payments[1], 510.0, kEps);
  EXPECT_NEAR(r.total_payment, 1030.0, kEps);
  EXPECT_NEAR(r.overpayment, 30.0, kEps);
}

TEST(CreditModel, AnnuityHandComputed) {
  // amount=1000, 2 months, 24%/yr -> 2%/month.
  // payment = 1000*0.02*1.02^2/(1.02^2-1) = 20.808/0.0404 = 515.049504950...
  CreditInput input{1000.0, 2, 24.0, CreditType::kAnnuity};
  auto r = CreditModel().Calculate(input);
  ASSERT_TRUE(r.Ok());
  ASSERT_EQ(r.monthly_payments.size(), 2u);
  EXPECT_NEAR(r.monthly_payments[0], 515.049504950495, 1e-6);
  EXPECT_NEAR(r.monthly_payments[1], 515.049504950495, 1e-6);
  EXPECT_NEAR(r.total_payment, 1030.09900990099, 1e-6);
  EXPECT_NEAR(r.overpayment, 30.09900990099, 1e-6);
}

TEST(CreditModel, AnnuityTotalMatchesDifferentiatedForZeroRate) {
  CreditInput annuity{5000.0, 5, 0.0, CreditType::kAnnuity};
  CreditInput differentiated{5000.0, 5, 0.0, CreditType::kDifferentiated};
  auto a = CreditModel().Calculate(annuity);
  auto d = CreditModel().Calculate(differentiated);
  EXPECT_NEAR(a.total_payment, d.total_payment, kEps);
}

TEST(CreditModel, InvalidAmountIsError) {
  CreditInput input{-1.0, 12, 10.0, CreditType::kAnnuity};
  auto r = CreditModel().Calculate(input);
  EXPECT_EQ(r.error, CalcError::kInvalidInput);
}

TEST(CreditModel, InvalidTermIsError) {
  CreditInput input{1000.0, 0, 10.0, CreditType::kAnnuity};
  auto r = CreditModel().Calculate(input);
  EXPECT_EQ(r.error, CalcError::kInvalidInput);
}

TEST(CreditModel, NegativeRateIsError) {
  CreditInput input{1000.0, 12, -5.0, CreditType::kAnnuity};
  auto r = CreditModel().Calculate(input);
  EXPECT_EQ(r.error, CalcError::kInvalidInput);
}
