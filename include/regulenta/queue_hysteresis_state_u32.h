#ifndef REGULENTA_QUEUE_HYSTERESIS_STATE_U32_H
#define REGULENTA_QUEUE_HYSTERESIS_STATE_U32_H
#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif
/* Set active at occupancy >= upper and clear it at occupancy <= lower.
 * Require lower < upper; invalid arguments leave *active unchanged. */
bool regulenta_queue_hysteresis_state_u32(uint32_t occupancy, uint32_t lower,
                                   uint32_t upper, bool *active);

#ifdef __cplusplus
} /* extern "C" */
#endif

#endif
