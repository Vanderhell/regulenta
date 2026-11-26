#ifndef REGULENTA_THRESHOLD_RELEASE_TIME_U32_H
#define REGULENTA_THRESHOLD_RELEASE_TIME_U32_H
#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif
typedef struct regulenta_threshold_release_state {
    uint32_t release_since;
    uint8_t release_pending;
    bool active;
} regulenta_threshold_release_state;
/* Require a continuously false threshold for delay ticks before releasing an
 * active state. A true threshold activates immediately and cancels pending
 * release. delay must be in [1, UINT32_MAX/2]; use modulo-2^32 elapsed time.
 * A gap longer than half-range restarts the pending interval. Invalid state
 * or arguments leave the state unchanged. */
bool regulenta_threshold_release_time_u32(regulenta_threshold_release_state *state,
                                   uint32_t now, uint32_t delay,
                                   bool threshold);

#ifdef __cplusplus
} /* extern "C" */
#endif

#endif
