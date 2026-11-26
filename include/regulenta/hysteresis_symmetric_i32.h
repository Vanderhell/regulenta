#ifndef REGULENTA_HYSTERESIS_SYMMETRIC_I32_H
#define REGULENTA_HYSTERESIS_SYMMETRIC_I32_H
#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif
/* Stateful symmetric hysteresis. radius must be nonzero. An inactive state
 * activates at x >= center + radius; an active state releases at
 * x <= center - radius. Invalid input leaves *active unchanged. */
bool regulenta_hysteresis_symmetric_i32(int32_t x, int32_t center, uint32_t radius,
                                 bool *active);

#ifdef __cplusplus
} /* extern "C" */
#endif

#endif
