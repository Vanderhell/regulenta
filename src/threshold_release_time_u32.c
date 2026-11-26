#include <regulenta/threshold_release_time_u32.h>
#include <stddef.h>

bool regulenta_threshold_release_time_u32(regulenta_threshold_release_state *state,
                                   uint32_t now, uint32_t delay,
                                   bool threshold)
{
    uint32_t elapsed;
    uint32_t since;
    uint8_t pending;
    bool active;
    if (state == NULL || delay == 0u || delay > UINT32_MAX / 2u ||
        state->release_pending > 1u || (!state->active && state->release_pending != 0u))
        return false;
    since = state->release_since;
    pending = state->release_pending;
    active = state->active;
    if (threshold) {
        active = true;
        pending = 0u;
    } else if (active) {
        if (pending == 0u) {
            since = now;
            pending = 1u;
        } else {
            elapsed = now - since;
            if (elapsed > UINT32_MAX / 2u) {
                since = now;
            } else if (elapsed >= delay) {
                active = false;
                pending = 0u;
            }
        }
    }
    state->release_since = since;
    state->release_pending = pending;
    state->active = active;
    return true;
}
