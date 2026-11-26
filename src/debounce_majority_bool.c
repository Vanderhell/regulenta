#include <regulenta/debounce_majority_bool.h>
#include <stddef.h>
bool regulenta_debounce_majority_bool(regulenta_debounce_majority_state *state,
                               uint8_t window, bool sample,
                               bool *stable, bool *ready)
{
    uint32_t history, mask, bits;
    uint8_t valid;
    uint8_t ones = 0u;
    if (state == NULL || stable == NULL || ready == NULL || window == 0u ||
        window > 31u || (window & 1u) == 0u) return false;
    history = state->history;
    valid = state->valid;
    if (valid > window || (valid < 32u && (history >> valid) != 0u)) return false;
    mask = (UINT32_C(1) << window) - 1u;
    history = ((history << 1) | (sample ? 1u : 0u)) & mask;
    if (valid < window) ++valid;
    *ready = valid == window;
    if (*ready) {
        bits = history;
        while (bits != 0u) { bits &= bits - 1u; ++ones; }
        *stable = ones > (uint8_t)(window / 2u);
    }
    state->history = history;
    state->valid = valid;
    return true;
}
