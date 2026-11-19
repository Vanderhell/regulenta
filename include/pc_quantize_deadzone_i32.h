#ifndef RM_QUANTIZE_DEADZONE_I32_H
#define RM_QUANTIZE_DEADZONE_I32_H
#include <stdbool.h>
#include <stdint.h>
/* Zero inside deadzone; quantize distance beyond its edge to nearest-even steps. */
bool pc_quantize_deadzone_i32(int32_t value, int32_t deadzone,
                              int32_t step, int32_t *quantized);
#endif
