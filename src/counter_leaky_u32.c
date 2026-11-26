#include <regulenta/counter_leaky_u32.h>

bool regulenta_counter_leaky_u32(uint32_t now, uint32_t capacity, uint32_t leak_interval,
                          regulenta_counter_leaky_u32_state *state, bool *admitted)
{
    uint32_t elapsed, accumulated, leaked;
    if (state == 0 || admitted == 0 || capacity == 0u || leak_interval == 0u ||
        leak_interval > (uint32_t)INT32_MAX ||
        (state->initialized && (state->level > capacity || state->leak_remainder >= leak_interval)))
        return false;
    if (!state->initialized) {
        state->level = 0u;
        state->last_tick = now;
        state->leak_remainder = 0u;
        state->initialized = true;
    } else {
        elapsed = now - state->last_tick;
        if (elapsed > (uint32_t)INT32_MAX)
            return false;
        accumulated = elapsed + state->leak_remainder;
        leaked = accumulated / leak_interval;
        state->leak_remainder = accumulated % leak_interval;
        state->last_tick = now;
        if (leaked >= state->level) {
            state->level = 0u;
            state->leak_remainder = 0u;
        } else {
            state->level -= leaked;
        }
    }
    *admitted = state->level < capacity;
    if (*admitted)
        ++state->level;
    return true;
}

