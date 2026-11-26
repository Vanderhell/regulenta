#include <regulenta/output_min_on_enforce_bool.h>

#include <stddef.h>

bool regulenta_output_min_on_enforce_bool(regulenta_output_min_on_state *state,
                                   bool request_on, uint32_t now,
                                   uint32_t min_on_ticks, bool *output)
{
    regulenta_output_min_on_state next;

    if (state == NULL || output == NULL || min_on_ticks > UINT32_MAX / 2u ||
        state->initialized > 1u || state->output > 1u ||
        (state->initialized == 0u && state->output != 0u)) {
        return false;
    }

    next = *state;
    if (next.initialized == 0u) {
        next.initialized = 1u;
        next.output = request_on ? 1u : 0u;
        if (request_on) {
            next.on_since = now;
        }
    } else if (next.output == 0u) {
        if (request_on) {
            next.output = 1u;
            next.on_since = now;
        }
    } else if (!request_on && (uint32_t)(now - next.on_since) >= min_on_ticks) {
        next.output = 0u;
    }

    *state = next;
    *output = next.output != 0u;
    return true;
}
