#ifndef REGULENTA_OUTPUT_MIN_ON_ENFORCE_BOOL_H
#define REGULENTA_OUTPUT_MIN_ON_ENFORCE_BOOL_H

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    uint32_t on_since;
    uint8_t output;
    uint8_t initialized;
} regulenta_output_min_on_state;

/*
 * Apply a requested output with enforced minimum-on dwell.
 * First update starts from off. An on request energizes immediately; an off
 * request is held while (now - on_since) modulo 2^32 is below min_on_ticks.
 * min_on_ticks must be <= UINT32_MAX/2 and update gaps must remain below the
 * uint32 half range. Keep min_on_ticks fixed while output is on. The elapsed
 * interval to the first off request must be less than one full uint32 cycle.
 * State and output storage must not overlap. On failure, state and *output
 * are unchanged.
 */
bool regulenta_output_min_on_enforce_bool(regulenta_output_min_on_state *state,
                                   bool request_on, uint32_t now,
                                   uint32_t min_on_ticks, bool *output);


#ifdef __cplusplus
} /* extern "C" */
#endif

#endif
