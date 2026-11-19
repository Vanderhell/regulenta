#ifndef RM_CONTROL_OUTPUT_SLEW_I32_H
#define RM_CONTROL_OUTPUT_SLEW_I32_H
#include <stdint.h>
/* Move signed current toward target by at most max_step; never overshoot. */
int32_t pc_control_output_slew_i32(int32_t current, int32_t target, uint32_t max_step);
#endif
