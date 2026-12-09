#include <gtest/gtest.h>

#include "graph_model.h"

using s21::CalcError;
using s21::GraphModel;

TEST(GraphModel, LinearFunctionProducesExpectedPointCount) {
  auto r = GraphModel().Generate("x", -10, 10, -1000, 1000, 21);
  ASSERT_EQ(r.error, CalcError::kOk);
  EXPECT_EQ(r.points.size(), 21u);
}

TEST(GraphModel, PointsSatisfyExpression) {
  auto r = GraphModel().Generate("x^2", -5, 5, -1000, 1000, 11);
  ASSERT_EQ(r.error, CalcError::kOk);
  for (const auto& p : r.points) {
    EXPECT_NEAR(p.y, p.x * p.x, 1e-6);
  }
}

TEST(GraphModel, SkipsPointsOutsideCodomain) {
  auto r = GraphModel().Generate("x^2", -1000, 1000, -10, 10, 401);
  ASSERT_EQ(r.error, CalcError::kOk);
  for (const auto& p : r.points) {
    EXPECT_LE(p.y, 10.0);
    EXPECT_GE(p.y, -10.0);
  }
}

TEST(GraphModel, StructuralErrorPropagates) {
  auto r = GraphModel().Generate("2+*3", -10, 10, -10, 10, 11);
  EXPECT_EQ(r.error, CalcError::kInvalidSyntax);
}

TEST(GraphModel, DomainClampedToLimit) {
  auto r = GraphModel().Generate("x", -1e9, 1e9, -1e9, 1e9, 11);
  ASSERT_EQ(r.error, CalcError::kOk);
  for (const auto& p : r.points) {
    EXPECT_LE(p.x, GraphModel::kDomainLimit);
    EXPECT_GE(p.x, -GraphModel::kDomainLimit);
  }
}

TEST(GraphModel, SkipsUndefinedPointsLikeTanAsymptote) {
  auto r = GraphModel().Generate("tan(x)", -10, 10, -50, 50, 2001);
  ASSERT_EQ(r.error, CalcError::kOk);
  for (const auto& p : r.points) {
    EXPECT_LE(p.y, 50.0);
    EXPECT_GE(p.y, -50.0);
  }
}
