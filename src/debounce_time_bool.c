#include <regulenta/debounce_time_bool.h>
#include <stddef.h>

bool regulenta_debounce_time_bool(regulenta_debounce_time_state *state, uint32_t now,
                           uint32_t delay, bool sample, bool *stable)
{
    uint32_t elapsed;
    if (state == NULL || stable == NULL || delay == 0u ||
        delay > UINT32_MAX / 2u || state->pending_valid > 1u) return false;
    if (!state->pending_valid) {
        if (sample == *stable) return true;
        state->pending_since = now;
        state->pending_value = sample;
        state->pending_valid = 1u;
        return true;
    }
    if (sample == *stable) {
        state->pending_valid = 0u;
        return true;
    }
    if (sample != state->pending_value) {
        state->pending_since = now;
        state->pending_value = sample;
        return true;
    }
    elapsed = now - state->pending_since;
    if (elapsed > UINT32_MAX / 2u) {
        state->pending_since = now;
    } else if (elapsed >= delay) {
        *stable = state->pending_value;
        state->pending_valid = 0u;
    }
    return true;
}
