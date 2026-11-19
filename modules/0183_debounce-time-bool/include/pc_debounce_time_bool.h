#ifndef RM_DEBOUNCE_TIME_BOOL_H
#define RM_DEBOUNCE_TIME_BOOL_H
#include <stdbool.h>
#include <stdint.h>

typedef struct {
    uint32_t pending_since;
    uint8_t pending_valid;
    bool pending_value;
} pc_debounce_time_state;

/* Initialize state with {0u, 0u, false}. delay must be in [1, 2^31-1]. */
bool pc_debounce_time_bool(pc_debounce_time_state *state, uint32_t now,
                           uint32_t delay, bool sample, bool *stable);
#endif
