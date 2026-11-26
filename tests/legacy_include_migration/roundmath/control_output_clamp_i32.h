#ifndef RM_CONTROL_OUTPUT_CLAMP_I32_H
#define RM_CONTROL_OUTPUT_CLAMP_I32_H
#include <stdbool.h>
#include <stdint.h>
/* Clamp value to the inclusive [lower, upper] interval. Invalid arguments
 * return false and leave *output unchanged. */
bool pc_control_output_clamp_i32(int32_t value, int32_t lower, int32_t upper, int32_t *output);
#endif
