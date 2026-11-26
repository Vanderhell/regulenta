#ifndef REGULENTA_DEBOUNCE_TIME_BOOL_H
#define REGULENTA_DEBOUNCE_TIME_BOOL_H
#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    uint32_t pending_since;
    uint8_t pending_valid;
    bool pending_value;
} regulenta_debounce_time_state;

/* Initialize state with {0u, 0u, false}. delay must be in [1, 2^31-1]. */
bool regulenta_debounce_time_bool(regulenta_debounce_time_state *state, uint32_t now,
                           uint32_t delay, bool sample, bool *stable);

#ifdef __cplusplus
} /* extern "C" */
#endif

#endif
