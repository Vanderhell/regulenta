#ifndef RM_THRESHOLD_SPECIFICITY_HINT_Q_H
#define RM_THRESHOLD_SPECIFICITY_HINT_Q_H

#include <stdbool.h>
#include <stdint.h>

/*
 * Encode empirical threshold specificity (true-negative rate) as
 * round_nearest_even(true_negative * 2^fractional_bits /
 *                    (true_negative + false_positive)).
 * fractional_bits is 0..30. False is returned for null output, zero actual
 * negatives, or an invalid scale; output is unchanged on failure.
 * The value is an empirical hint, not a population-confidence guarantee.
 */
bool pc_threshold_specificity_hint_q(uint32_t true_negative,
                                     uint32_t false_positive,
                                     unsigned fractional_bits,
                                     int32_t *specificity_q);

#endif
