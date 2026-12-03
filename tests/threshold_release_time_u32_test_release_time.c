#include <regulenta/threshold_release_time_u32.h>
#include <stdint.h>
#include <stdio.h>

#define CHECK(x) do { if (!(x)) { fprintf(stderr, "FAIL %s:%d: %s\n", __FILE__, __LINE__, #x); return 1; } } while (0)

static uint32_t next_u32(uint32_t *state)
{
    *state = *state * UINT32_C(1664525) + UINT32_C(1013904223);
    return *state;
}

static void reference_step(regulenta_threshold_release_state *state,
                           uint32_t now, uint32_t delay, bool threshold)
{
    if (threshold) {
        state->active = true;
        state->release_pending = 0u;
    } else if (state->active) {
        if (state->release_pending == 0u) {
            state->release_since = now;
            state->release_pending = 1u;
        } else {
            const uint32_t elapsed = now - state->release_since;
            if (elapsed > UINT32_MAX / 2u) {
                state->release_since = now;
            } else if (elapsed >= delay) {
                state->active = false;
                state->release_pending = 0u;
            }
        }
    }
}

static int same_state(const regulenta_threshold_release_state *a,
                      const regulenta_threshold_release_state *b)
{
    return a->release_since == b->release_since &&
           a->release_pending == b->release_pending && a->active == b->active;
}

int main(void)
{
    regulenta_threshold_release_state state = { 0u, 0u, false };
    regulenta_threshold_release_state expected;
    regulenta_threshold_release_state invalid;
    uint32_t seed = UINT32_C(0x93951a7d), iteration;

    CHECK(regulenta_threshold_release_time_u32(&state, 10u, 5u, true));
    CHECK(state.active && state.release_pending == 0u);
    CHECK(regulenta_threshold_release_time_u32(&state, 11u, 5u, false));
    CHECK(state.active && state.release_pending == 1u && state.release_since == 11u);
    CHECK(regulenta_threshold_release_time_u32(&state, 16u, 5u, false));
    CHECK(!state.active && state.release_pending == 0u);

    state = (regulenta_threshold_release_state){ 0u, 0u, true };
    CHECK(regulenta_threshold_release_time_u32(&state, UINT32_MAX - 2u, 5u, false));
    CHECK(regulenta_threshold_release_time_u32(&state, 1u, 5u, false));
    CHECK(state.active && state.release_pending == 1u && state.release_since == UINT32_MAX - 2u);
    CHECK(regulenta_threshold_release_time_u32(&state, 3u, 5u, false));
    CHECK(!state.active && state.release_pending == 0u);

    invalid = (regulenta_threshold_release_state){ 77u, 2u, true };
    state = invalid;
    CHECK(!regulenta_threshold_release_time_u32(&state, 0u, 1u, false) && same_state(&state, &invalid));
    invalid = (regulenta_threshold_release_state){ 88u, 1u, false };
    state = invalid;
    CHECK(!regulenta_threshold_release_time_u32(&state, 0u, 1u, false) && same_state(&state, &invalid));
    CHECK(!regulenta_threshold_release_time_u32(&state, 0u, 0u, false) && same_state(&state, &invalid));
    CHECK(!regulenta_threshold_release_time_u32(&state, 0u, UINT32_C(0x80000000), false) && same_state(&state, &invalid));
    CHECK(!regulenta_threshold_release_time_u32(NULL, 0u, 1u, false));

    for (iteration = 0u; iteration < 100000u; ++iteration) {
        const uint32_t now = next_u32(&seed);
        const uint32_t delay = 1u + (next_u32(&seed) % UINT32_C(0x7fffffff));
        const bool threshold = (next_u32(&seed) & 1u) != 0u;
        if ((iteration & 7u) == 0u) {
            state.release_since = now - delay;
            state.release_pending = 1u;
            state.active = true;
        } else if ((iteration & 7u) == 1u) {
            state.release_since = now - UINT32_C(0x80000000);
            state.release_pending = 1u;
            state.active = true;
        } else {
            state.release_since = next_u32(&seed);
            state.active = (next_u32(&seed) & 1u) != 0u;
            state.release_pending = state.active ? (uint8_t)(next_u32(&seed) & 1u) : 0u;
        }
        expected = state;
        reference_step(&expected, now, delay, threshold);
        CHECK(regulenta_threshold_release_time_u32(&state, now, delay, threshold));
        CHECK(same_state(&state, &expected));
    }
    return 0;
}
