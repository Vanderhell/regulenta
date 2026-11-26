#include <regulenta/event_refractory_gate_u32.h>
#include <stddef.h>
bool regulenta_event_refractory_gate_u32(regulenta_event_refractory_state *state,
                                  uint32_t now, uint32_t refractory,
                                  bool event, bool *accepted)
{
    uint32_t elapsed;
    if (state == NULL || accepted == NULL ||
        refractory > UINT32_MAX / 2u || state->initialized > 1u) return false;
    *accepted = false;
    if (!event) return true;
    if (!state->initialized || refractory == 0u) {
        state->last_allowed = now;
        state->initialized = 1u;
        *accepted = true;
        return true;
    }
    elapsed = now - state->last_allowed;
    if (elapsed > UINT32_MAX / 2u) {
        state->last_allowed = now;
    } else if (elapsed >= refractory) {
        state->last_allowed = now;
        *accepted = true;
    }
    return true;
}
