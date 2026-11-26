#ifndef REGULENTA_CONTROL_OUTPUT_SLEW_I32_H
#define REGULENTA_CONTROL_OUTPUT_SLEW_I32_H
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif
/* Move signed current toward target by at most max_step; never overshoot. */
int32_t regulenta_control_output_slew_i32(int32_t current, int32_t target, uint32_t max_step);

#ifdef __cplusplus
} /* extern "C" */
#endif

#endif
