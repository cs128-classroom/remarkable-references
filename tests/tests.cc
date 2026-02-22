// clang-format off
/////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////
//  Written By : <Your Name>                  Environment : ubuntu:bionic               //
//  Date ......: <00/00/00>                      Compiler ...: clang-10                    //
/////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////
// clang-format on
/////////////////////////////////////////////////////////////////////////////////////////////
//                             Framework Set-up //
/////////////////////////////////////////////////////////////////////////////////////////////
#ifndef CATCH_CONFIG_MAIN
#  define CATCH_CONFIG_MAIN
#endif
#include "catch.hpp"
/////////////////////////////////////////////////////////////////////////////////////////////
//                                 Includes //
/////////////////////////////////////////////////////////////////////////////////////////////
#include <stdexcept>

#include "solution.hpp"

// ═══════════════════════════════════════════════════════════════════
// ComputeDiscountPrice
// ═══════════════════════════════════════════════════════════════════

TEST_CASE("ComputeDiscountPrice — correct discounted value returned",
          "[discount]") {
  SECTION("50% off $100 returns 50.0") {
    REQUIRE(ComputeDiscountPrice(100, 50.0) == Approx(50.0));
  }

  SECTION("25% off $200 returns 150.0") {
    REQUIRE(ComputeDiscountPrice(200, 25.0) == Approx(150.0));
  }

  SECTION("0% off $80 returns 80.0 — no discount applied") {
    REQUIRE(ComputeDiscountPrice(80, 0.0) == Approx(80.0));
  }

  SECTION("100% off $50 returns 0.0 — fully discounted") {
    REQUIRE(ComputeDiscountPrice(50, 100.0) == Approx(0.0));
  }

  SECTION("10% off $99 returns 89.1") {
    REQUIRE(ComputeDiscountPrice(99, 10.0) == Approx(89.1));
  }

  SECTION("75% off $400 returns 100.0") {
    REQUIRE(ComputeDiscountPrice(400, 75.0) == Approx(100.0));
  }
}

TEST_CASE("ComputeDiscountPrice — original price is never modified",
          "[discount]") {
  SECTION("originalPrice unchanged after 50% discount") {
    unsigned int price = 100;
    ComputeDiscountPrice(price, 50.0);
    REQUIRE(price == 100);
  }

  SECTION("originalPrice unchanged after 0% discount") {
    unsigned int price = 200;
    ComputeDiscountPrice(price, 0.0);
    REQUIRE(price == 200);
  }

  SECTION("originalPrice unchanged after 100% discount") {
    unsigned int price = 75;
    ComputeDiscountPrice(price, 100.0);
    REQUIRE(price == 75);
  }

  SECTION("percentOff unchanged after call") {
    unsigned int price = 100;
    double percent = 30.0;
    ComputeDiscountPrice(price, percent);
    REQUIRE(percent == Approx(30.0));
  }

  SECTION("calling twice does not compound discounts on original") {
    unsigned int price = 100;
    ComputeDiscountPrice(price, 50.0);
    ComputeDiscountPrice(price, 50.0);
    REQUIRE(price == 100);
  }
}

// ═══════════════════════════════════════════════════════════════════
// ApplyLatePenalty
// ═══════════════════════════════════════════════════════════════════

TEST_CASE("ApplyLatePenalty — score is modified on the original student",
          "[penalty]") {
  SECTION("10 point penalty reduces score from 90 to 80") {
    Student s{"Alice", 90.0};
    ApplyLatePenalty(s, 10.0);
    REQUIRE(s.score == Approx(80.0));
  }

  SECTION("0 point penalty leaves score unchanged") {
    Student s{"Bob", 75.0};
    ApplyLatePenalty(s, 0.0);
    REQUIRE(s.score == Approx(75.0));
  }

  SECTION("penalty larger than score clamps to zero not negative") {
    Student s{"Carol", 5.0};
    ApplyLatePenalty(s, 20.0);
    REQUIRE(s.score >= 0.0);
  }

  SECTION("penalty applied to perfect score") {
    Student s{"Dave", 100.0};
    ApplyLatePenalty(s, 15);
    REQUIRE(s.score == Approx(85.0));
  }

  SECTION("name is not modified by penalty") {
    Student s{"Eve", 88.0};
    ApplyLatePenalty(s, 8.0);
    REQUIRE(s.name == "Eve");
  }

  SECTION("penalty of exactly the score results in zero") {
    Student s{"Frank", 50.0};
    ApplyLatePenalty(s, 50.0);
    REQUIRE(s.score == Approx(0.0));
  }
}

TEST_CASE(
    "ApplyLatePenalty — change is visible in caller after function returns",
    "[penalty]") {
  SECTION("score change visible — confirms correct param choice") {
    Student s{"Grace", 95.0};
    ApplyLatePenalty(s, 5.0);
    REQUIRE(s.score == Approx(90.0));
    REQUIRE(s.score != Approx(95.0));
  }

  SECTION("calling twice applies penalty twice to same student") {
    Student s{"Henry", 100.0};
    ApplyLatePenalty(s, 10.0);
    ApplyLatePenalty(s, 10.0);
    REQUIRE(s.score == Approx(80.0));
  }

  SECTION("two different students penalized independently") {
    Student s1{"Iris", 90.0};
    Student s2{"James", 80.0};
    ApplyLatePenalty(s1, 10.0);
    ApplyLatePenalty(s2, 20.0);
    REQUIRE(s1.score == Approx(80.0));
    REQUIRE(s2.score == Approx(60.0));
  }
}

// ═══════════════════════════════════════════════════════════════════
// NormalizeEngagement
// ═══════════════════════════════════════════════════════════════════

TEST_CASE("NormalizeEngagement — scores are correctly normalized",
          "[normalize]") {
  SECTION("standard case — six mixed scores") {
    double scores[] = {200.0, 950.0, 430.0, 750.0, 100.0, 600.0};
    NormalizeEngagement(scores, 6);
    // min = 100, max = 950, range = 850
    REQUIRE(scores[0] == Approx(11.76).epsilon(0.01));
    REQUIRE(scores[1] == Approx(100.0).epsilon(0.01));
    REQUIRE(scores[2] == Approx(38.82).epsilon(0.01));
    REQUIRE(scores[3] == Approx(76.47).epsilon(0.01));
    REQUIRE(scores[4] == Approx(0.0).epsilon(0.01));
    REQUIRE(scores[5] == Approx(58.82).epsilon(0.01));
  }

  SECTION("minimum value always normalizes to exactly 0.0") {
    double scores[] = {10.0, 50.0, 90.0};
    NormalizeEngagement(scores, 3);
    REQUIRE(scores[0] == Approx(0.0));
  }

  SECTION("maximum value always normalizes to exactly 100.0") {
    double scores[] = {10.0, 50.0, 90.0};
    NormalizeEngagement(scores, 3);
    REQUIRE(scores[2] == Approx(100.0));
  }

  SECTION("two element array — min becomes 0, max becomes 100") {
    double scores[] = {25.0, 75.0};
    NormalizeEngagement(scores, 2);
    REQUIRE(scores[0] == Approx(0.0));
    REQUIRE(scores[1] == Approx(100.0));
  }

  SECTION("single element array does not crash") {
    double scores[] = {42.0};
    REQUIRE_NOTHROW(NormalizeEngagement(scores, 1));
  }

  SECTION("all scores identical does not crash or produce NaN") {
    double scores[] = {50.0, 50.0, 50.0};
    REQUIRE_NOTHROW(NormalizeEngagement(scores, 3));
    for (int i = 0; i < 3; i++) {
      REQUIRE_FALSE(std::isnan(scores[i]));
    }
  }

  SECTION("all scores identical produces values in valid range") {
    double scores[] = {50.0, 50.0, 50.0};
    NormalizeEngagement(scores, 3);
    for (int i = 0; i < 3; i++) {
      REQUIRE(scores[i] >= 0.0);
      REQUIRE(scores[i] <= 100.0);
    }
  }

  SECTION("all normalized scores fall between 0 and 100 inclusive") {
    double scores[] = {1.0, 500.0, 250.0, 999.0, 42.0, 768.0};
    NormalizeEngagement(scores, 6);
    for (int i = 0; i < 6; i++) {
      REQUIRE(scores[i] >= 0.0);
      REQUIRE(scores[i] <= 100.0);
    }
  }
}

TEST_CASE("normalizeEngagement — modifications visible in original array",
          "[normalize]") {
  SECTION("values in original array are changed after call") {
    double scores[] = {100.0, 500.0, 900.0};
    double original[] = {100.0, 500.0, 900.0};
    NormalizeEngagement(scores, 3);
    // At least one value must have changed
    bool anyChanged = false;
    for (int i = 0; i < 3; i++) {
      if (scores[i] != original[i]) {
        anyChanged = true;
        break;
      }
    }
    REQUIRE(anyChanged);
  }

  SECTION("two-pass requirement — first element normalized using global min") {
    // min is at index 4 (value 10), not at index 0
    // if student normalizes in one pass they compute wrong min
    // and element 0 will be wrong
    double scores[] = {200.0, 400.0, 600.0, 800.0, 10.0};
    NormalizeEngagement(scores, 5);
    // min = 10, max = 800, range = 790
    // scores[0] = (200 - 10) / 790 * 100 = 24.05
    REQUIRE(scores[0] == Approx(24.05).epsilon(0.01));
  }

  SECTION("two-pass requirement — last element normalized using global max") {
    // max is at index 0, last element should still normalize correctly
    double scores[] = {900.0, 100.0, 300.0, 500.0, 700.0};
    NormalizeEngagement(scores, 5);
    // min = 100, max = 900, range = 800
    // scores[4] = (700 - 100) / 800 * 100 = 75.0
    REQUIRE(scores[4] == Approx(75.0).epsilon(0.01));
  }
}
// ================================================================
// SimulateBonusScore
// ================================================================

TEST_CASE(
    "SimulateBonusScore - returns projected score without modifying caller",
    "[simulate]") {
  SECTION("adds bonus and returns projected score") {
    REQUIRE(SimulateBonusScore(80.0, 5.0) == Approx(85.0));
  }

  SECTION("zero bonus returns same score") {
    REQUIRE(SimulateBonusScore(72.5, 0.0) == Approx(72.5));
  }

  SECTION("projected score is clamped at 100") {
    REQUIRE(SimulateBonusScore(97.0, 10.0) == Approx(100.0));
  }

  SECTION("projected score is clamped at 0") {
    REQUIRE(SimulateBonusScore(-5.0, 2.0) == Approx(0.0));
  }

  SECTION("caller variables remain unchanged after call") {
    double current = 84.0;
    double bonus = 6.0;
    double projected = SimulateBonusScore(current, bonus);

    REQUIRE(projected == Approx(90.0));
    REQUIRE(current == Approx(84.0));
    REQUIRE(bonus == Approx(6.0));
  }

  SECTION("calling repeatedly does not mutate original input") {
    double current = 90.0;

    REQUIRE(SimulateBonusScore(current, 5.0) == Approx(95.0));
    REQUIRE(SimulateBonusScore(current, 15.0) == Approx(100.0));
    REQUIRE(current == Approx(90.0));
  }
}

// ================================================================
// ApplyRegradeAdjustment
// ================================================================

TEST_CASE("ApplyRegradeAdjustment - updates original score in place",
          "[regrade]") {
  SECTION("positive adjustment increases score") {
    double score = 80.0;
    ApplyRegradeAdjustment(score, 5.0);
    REQUIRE(score == Approx(85.0));
  }

  SECTION("negative adjustment decreases score") {
    double score = 80.0;
    ApplyRegradeAdjustment(score, -7.5);
    REQUIRE(score == Approx(72.5));
  }

  SECTION("score is clamped to 100 when adjustment goes over") {
    double score = 99.0;
    ApplyRegradeAdjustment(score, 10.0);
    REQUIRE(score == Approx(100.0));
  }

  SECTION("score is clamped to 0 when adjustment goes below") {
    double score = 4.0;
    ApplyRegradeAdjustment(score, -20.0);
    REQUIRE(score == Approx(0.0));
  }

  SECTION("change is visible in caller after function returns") {
    double score = 70.0;
    ApplyRegradeAdjustment(score, 3.0);
    REQUIRE(score == Approx(73.0));
    REQUIRE(score != Approx(70.0));
  }

  SECTION("multiple regrades accumulate on same variable") {
    double score = 90.0;
    ApplyRegradeAdjustment(score, -5.0);
    ApplyRegradeAdjustment(score, 2.0);
    ApplyRegradeAdjustment(score, 20.0);
    REQUIRE(score == Approx(100.0));
  }
}

// ================================================================
// PickLowerScore
// ================================================================

TEST_CASE("PickLowerScore - returns lower score or nullptr", "[picklower]") {
  SECTION("both params nullptr returns nullptr") {
    double* result = PickLowerScore(nullptr, nullptr);
    REQUIRE(result == nullptr);
  }

  SECTION("if scoreA is nullptr returns scoreB") {
    double b = 82.0;
    double* result = PickLowerScore(nullptr, &b);
    REQUIRE(result == &b);
    REQUIRE(*result == Approx(82.0));
  }

  SECTION("if scoreB is nullptr returns scoreA") {
    double a = 91.0;
    double* result = PickLowerScore(&a, nullptr);
    REQUIRE(result == &a);
    REQUIRE(*result == Approx(91.0));
  }

  SECTION("returns pointer to scoreA when scoreA is lower") {
    double a = 65.0;
    double b = 88.0;
    double* result = PickLowerScore(&a, &b);
    REQUIRE(result == &a);
    REQUIRE(*result == Approx(65.0));
  }

  SECTION("returns pointer to scoreB when scoreB is lower") {
    double a = 92.0;
    double b = 71.0;
    double* result = PickLowerScore(&a, &b);
    REQUIRE(result == &b);
    REQUIRE(*result == Approx(71.0));
  }

  SECTION("tie returns scoreA (first argument)") {
    double a = 77.0;
    double b = 77.0;
    double* result = PickLowerScore(&a, &b);
    REQUIRE(result == &a);
    REQUIRE(*result == Approx(77.0));
  }

  SECTION("caller can modify returned chosen score") {
    double a = 95.0;
    double b = 60.0;

    double* result = PickLowerScore(&a, &b);
    REQUIRE(result == &b);

    *result = 75.0;
    REQUIRE(b == Approx(75.0));
    REQUIRE(a == Approx(95.0));
  }

  SECTION("works with negative values too") {
    double a = -5.0;
    double b = 10.0;
    double* result = PickLowerScore(&a, &b);
    REQUIRE(result == &a);
    REQUIRE(*result == Approx(-5.0));
  }
}