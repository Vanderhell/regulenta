#ifndef REGULENTA_THRESHOLD_SENSITIVITY_Q_H
#define REGULENTA_THRESHOLD_SENSITIVITY_Q_H

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/*
 * Encode threshold sensitivity (true-positive rate) as
 * round_nearest_even(true_positive * 2^fractional_bits /
 *                    (true_positive + false_negative)).
 * fractional_bits is 0..30. False is returned for null output, zero actual
 * positives, or an invalid scale; output is unchanged on failure.
 */
bool regulenta_threshold_sensitivity_q(uint32_t true_positive,
                                uint32_t false_negative,
                                unsigned fractional_bits,
                                int32_t *sensitivity_q);


#ifdef __cplusplus
} /* extern "C" */
#endif

#endif
