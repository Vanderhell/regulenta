#ifndef REGULENTA_DEADZONE_SOFT_Q_H
#define REGULENTA_DEADZONE_SOFT_Q_H
#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif
/* Subtract a symmetric deadzone from input_raw, returning zero inside it.
 * deadzone_raw must be nonnegative; null output or a negative deadzone fails
 * without writing. Inputs and output use the same raw fixed-point scale. */
bool regulenta_deadzone_soft_q(int32_t input_raw, int32_t deadzone_raw, int32_t *out_raw);

#ifdef __cplusplus
} /* extern "C" */
#endif

#endif
