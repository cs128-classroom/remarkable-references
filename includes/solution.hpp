#ifndef SOLUTION_HPP
#define SOLUTION_HPP

#include <vector>

#include "student.hpp"

/* INSTRUCTIONS:
 * For each scenario below, uncomment the correct
 * function header. Then, implement the function
 * in solution.cc.
 */

// -------------------------------------------------------------------------------

/**
 * SCENARIO 1:
 * Given an original price and the
 * percent off you must find the new price
 * while leaving the original price unmodified
 *
 * How should the values be passed?
 * Uncomment the correct choice.
 */

// double ComputeDiscountPrice(unsigned int originalPrice, double percentOff);
// double ComputeDiscountPrice(unsigned int& originalPrice, double percentOff);
// double ComputeDiscountPrice(unsigned int* originalPrice, double percentOff);

// -------------------------------------------------------------------------------

/**
 * SCENARIO 2:
 * Takes in a struct Student
 * defined in student.hpp
 * you must apply the late penalty
 * to the studnet's score
 *
 * TIP: What is the most memory effecient method here?
 *
 * How should the values be passed?
 * Uncomment the correct choice.
 */

// void ApplyLatePenalty(Student student, double latePenalty);
// void ApplyLatePenalty(Student& student, double latePenalty);
// void ApplyLatePenalty(Student* student, double latePenalty);

// -------------------------------------------------------------------------------

/**
 * SCENARIO 3:
 * Normalizes every engagement score in the array to
 * fall between 0 and 100 using min-max normalization:
 *
 *   normalized = ((score - min) / (max - min)) * 100
 *
 * Updates every score directly in the original array.
 *
 * TIP: What happens to your formula if every score
 *      in the array is identical? Your function must
 *      handle this without crashing.
 *
 * TIP: Which parameter type allows `scores` to be an array?
 *
 * Determine how the parameters should be passed.
 * Uncomment the correct choice.
 */

// void NormalizeEngagement(double scores, int size);
// void NormalizeEngagement(double& scores, int size);
// void NormalizeEngagement(double* scores, int size);

// -------------------------------------------------------------------------------

/**
 * SCENARIO 4:
 * Computes what a student's score *would be*
 * after adding a tentative bonus. The final
 * score cannot exceed 100 and cannot be
 * less than 0.
 *
 * Return the projected score, but do NOT
 * modify the caller's original score.
 *
 * How should the values be passed?
 * Uncomment the correct choice.
 */

// double SimulateBonusScore(double currentScore, double bonus);
// double SimulateBonusScore(double& currentScore, double bonus);
// double SimulateBonusScore(double* currentScore, double bonus);

// -------------------------------------------------------------------------------

/**
 * SCENARIO 5:
 * Applies a regrade adjustment directly to a score
 * already stored in the gradebook. Adds the
 * adjustment to the score. The final
 * score cannot exceed 100 and cannot be
 * less than 0.
 *
 * The caller expects the original score variable
 * to be updated in place.
 *
 * TIP: This is just one number, but it is guaranteed
 *      to exist (it is never "missing").
 *
 * How should the values be passed?
 * Uncomment the correct choice.
 */

// void ApplyRegradeAdjustment(double score, double adjustment);
// void ApplyRegradeAdjustment(double& score, double adjustment);
// void ApplyRegradeAdjustment(double* score, double adjustment);

// -------------------------------------------------------------------------------

/**
 * SCENARIO 6:
 * Compares two exam scores and returns access to the
 * lower one so the caller can inspect or fix it.
 *
 * Either score may be missing, so the function must be
 * able to represent "no score provided" for either input.
 *
 * If both are missing, return nothing found.
 *
 * How should the values be passed?
 * Uncomment the correct choice.
 */

// double* PickLowerScore(double scoreA, double scoreB);
// double* PickLowerScore(double& scoreA, double& scoreB);
// double* PickLowerScore(double* scoreA, double* scoreB);

#endif  // SOLUTION_HPP
