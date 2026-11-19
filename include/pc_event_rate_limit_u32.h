#ifndef RM_EVENT_RATE_LIMIT_U32_H
#define RM_EVENT_RATE_LIMIT_U32_H
#include <stdbool.h>
#include <stdint.h>
typedef struct { uint32_t window_start; uint32_t accepted_count; uint8_t initialized; } pc_event_rate_state;
/* Admit at most max_events in each fixed window anchored by its first accepted event. */
bool pc_event_rate_limit_u32(pc_event_rate_state *state, uint32_t now,
                             uint32_t window_ticks, uint32_t max_events,
                             bool *accepted);
#endif
