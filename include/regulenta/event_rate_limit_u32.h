#ifndef REGULENTA_EVENT_RATE_LIMIT_U32_H
#define REGULENTA_EVENT_RATE_LIMIT_U32_H
#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif
typedef struct { uint32_t window_start; uint32_t accepted_count; uint8_t initialized; } regulenta_event_rate_state;
/* Admit at most max_events in each fixed window anchored by its first accepted event. */
bool regulenta_event_rate_limit_u32(regulenta_event_rate_state *state, uint32_t now,
                             uint32_t window_ticks, uint32_t max_events,
                             bool *accepted);

#ifdef __cplusplus
} /* extern "C" */
#endif

#endif
