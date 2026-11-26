#ifndef REGULENTA_QUANTIZE_DEADZONE_I32_H
#define REGULENTA_QUANTIZE_DEADZONE_I32_H
#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif
/* Zero inside deadzone; quantize distance beyond its edge to nearest-even steps. */
bool regulenta_quantize_deadzone_i32(int32_t value, int32_t deadzone,
                              int32_t step, int32_t *quantized);

#ifdef __cplusplus
} /* extern "C" */
#endif

#endif
