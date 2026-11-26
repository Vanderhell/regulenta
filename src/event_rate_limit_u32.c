#include <regulenta/event_rate_limit_u32.h>
#include <stddef.h>
bool regulenta_event_rate_limit_u32(regulenta_event_rate_state *state, uint32_t now,
                             uint32_t window_ticks, uint32_t max_events,
                             bool *accepted)
{
    uint32_t elapsed;
    if (state == NULL || accepted == NULL || window_ticks == 0u ||
        window_ticks > UINT32_MAX / 2u || max_events == 0u ||
        state->initialized > 1u ||
        (state->initialized != 0u && state->accepted_count == 0u)) return false;
    *accepted = false;
    if (state->initialized == 0u) {
        state->window_start = now;
        state->accepted_count = 1u;
        state->initialized = 1u;
        *accepted = true;
        return true;
    }
    elapsed = now - state->window_start;
    if (elapsed >= window_ticks) {
        state->window_start = now;
        state->accepted_count = 1u;
        *accepted = true;
    } else if (state->accepted_count < max_events) {
        ++state->accepted_count;
        *accepted = true;
    }
    return true;
}
