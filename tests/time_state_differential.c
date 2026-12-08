#include <stdbool.h>
#include <stdint.h>
#include <regulenta/debounce_time_bool.h>
#include <regulenta/event_rate_limit_u32.h>

#define CHECK(condition) do { if (!(condition)) return __LINE__; } while (0)

typedef struct {
    uint64_t pending_since;
    uint8_t pending_valid;
    bool pending_value;
    bool stable;
} debounce_reference_state;

typedef struct {
    uint64_t window_start;
    uint32_t accepted_count;
    bool initialized;
} rate_reference_state;

static uint32_t next_u32(uint32_t *state)
{
    uint32_t x = *state;
    x ^= x << 13;
    x ^= x >> 17;
    x ^= x << 5;
    *state = x;
    return x;
}

static void reference_debounce(debounce_reference_state *state,
                               uint64_t now, uint32_t delay, bool sample)
{
    if (state->pending_valid == 0u) {
        if (sample != state->stable) {
            state->pending_since = now;
            state->pending_value = sample;
            state->pending_valid = 1u;
        }
    } else if (sample == state->stable) {
        state->pending_valid = 0u;
    } else if (sample != state->pending_value) {
        state->pending_since = now;
        state->pending_value = sample;
    } else {
        const uint64_t elapsed = now - state->pending_since;
        if (elapsed > UINT32_MAX / 2u) {
            state->pending_since = now;
        } else if (elapsed >= delay) {
            state->stable = state->pending_value;
            state->pending_valid = 0u;
        }
    }
}

static bool reference_rate_limit(rate_reference_state *state, uint64_t now,
                                 uint32_t window, uint32_t maximum)
{
    if (!state->initialized) {
        state->window_start = now;
        state->accepted_count = 1u;
        state->initialized = true;
        return true;
    }
    if (now - state->window_start >= window) {
        state->window_start = now;
        state->accepted_count = 1u;
        return true;
    }
    if (state->accepted_count < maximum) {
        ++state->accepted_count;
        return true;
    }
    return false;
}

int main(void)
{
    uint32_t seed = UINT32_C(0x510e527f);
    uint64_t logical_now = (uint64_t)UINT32_MAX - UINT64_C(2500000);
    unsigned block, step;

    for (block = 0u; block < 1000u; ++block) {
        const uint32_t delay = (next_u32(&seed) % UINT32_C(5000000)) + 1u;
        const uint32_t window = (next_u32(&seed) % UINT32_C(5000000)) + 1u;
        const uint32_t maximum = (next_u32(&seed) % 8u) + 1u;
        regulenta_debounce_time_state actual_debounce = {0u, 0u, false};
        debounce_reference_state expected_debounce = {0u, 0u,
                                                       false, false};
        regulenta_event_rate_state actual_rate = {0u, 0u, 0u};
        rate_reference_state expected_rate = {0u, 0u, false};

        for (step = 0u; step < 100u; ++step) {
            const uint32_t increment = next_u32(&seed) % UINT32_C(50001);
            const bool sample = (next_u32(&seed) & 1u) != 0u;
            uint32_t now;
            bool actual_stable = expected_debounce.stable;
            bool actual_accepted = false;
            bool expected_accepted;
            logical_now += increment;
            now = (uint32_t)logical_now;

            reference_debounce(&expected_debounce, logical_now, delay, sample);
            CHECK(regulenta_debounce_time_bool(&actual_debounce, now, delay,
                                                sample, &actual_stable));
            CHECK(actual_stable == expected_debounce.stable);
            CHECK(actual_debounce.pending_valid ==
                  expected_debounce.pending_valid);
            CHECK(actual_debounce.pending_value ==
                  expected_debounce.pending_value);
            CHECK(actual_debounce.pending_since ==
                  (uint32_t)expected_debounce.pending_since);

            expected_accepted = reference_rate_limit(
                &expected_rate, logical_now, window, maximum);
            CHECK(regulenta_event_rate_limit_u32(&actual_rate, now, window,
                                                 maximum, &actual_accepted));
            CHECK(actual_accepted == expected_accepted);
            CHECK(actual_rate.initialized == (uint8_t)expected_rate.initialized);
            CHECK(actual_rate.accepted_count == expected_rate.accepted_count);
            CHECK(actual_rate.window_start == (uint32_t)expected_rate.window_start);
        }
    }

    /* Explicit exact-threshold and wrap-boundary scenarios. */
    {
        regulenta_debounce_time_state state = {0u, 0u, false};
        bool stable = false;
        CHECK(regulenta_debounce_time_bool(&state, UINT32_MAX - 2u, 5u,
                                            true, &stable));
        CHECK(!stable && state.pending_valid == 1u);
        CHECK(regulenta_debounce_time_bool(&state, 1u, 5u, true, &stable));
        CHECK(!stable);
        CHECK(regulenta_debounce_time_bool(&state, 2u, 5u, true, &stable));
        CHECK(stable && state.pending_valid == 0u);
    }
    {
        regulenta_event_rate_state state = {0u, 0u, 0u};
        bool accepted = false;
        CHECK(regulenta_event_rate_limit_u32(&state, UINT32_MAX - 2u,
                                              5u, 2u, &accepted) && accepted);
        CHECK(regulenta_event_rate_limit_u32(&state, UINT32_MAX - 1u,
                                              5u, 2u, &accepted) && accepted);
        CHECK(regulenta_event_rate_limit_u32(&state, 1u, 5u, 2u, &accepted) &&
              !accepted);
        CHECK(regulenta_event_rate_limit_u32(&state, 2u, 5u, 2u, &accepted) &&
              accepted && state.accepted_count == 1u);
    }
    return 0;
}
