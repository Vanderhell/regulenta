#include <regulenta/queue_hysteresis_state_u32.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#define CHECK(condition) do { \
    if (!(condition)) { \
        (void)fprintf(stderr, "CHECK failed at %s:%d: %s\n", \
                      __FILE__, __LINE__, #condition); \
        return EXIT_FAILURE; \
    } \
} while (0)

static uint32_t next_random(uint32_t *state)
{
    *state ^= *state << 13;
    *state ^= *state >> 17;
    *state ^= *state << 5;
    return *state;
}

static bool reference(uint32_t occupancy, uint32_t lower, uint32_t upper,
                      bool active)
{
    if (active) return occupancy > lower;
    return occupancy >= upper;
}

int main(void)
{
    bool active = false;
    uint32_t seed = UINT32_C(0x54f831a7);
    uint32_t i;

    CHECK(regulenta_queue_hysteresis_state_u32(0u, 5u, 10u, &active));
    CHECK(!active);
    CHECK(regulenta_queue_hysteresis_state_u32(10u, 5u, 10u, &active));
    CHECK(active);
    CHECK(regulenta_queue_hysteresis_state_u32(6u, 5u, 10u, &active));
    CHECK(active);
    CHECK(regulenta_queue_hysteresis_state_u32(5u, 5u, 10u, &active));
    CHECK(!active);
    active = false;
    CHECK(regulenta_queue_hysteresis_state_u32(UINT32_MAX, UINT32_MAX - 1u,
                                                UINT32_MAX, &active));
    CHECK(active);

    for (i = 0; i < UINT32_C(100000); ++i) {
        uint32_t occupancy = next_random(&seed);
        uint32_t lower = next_random(&seed);
        uint32_t upper = next_random(&seed);
        bool before = (next_random(&seed) & 1u) != 0u;
        bool expected;
        if (upper <= lower) {
            uint32_t swap = lower;
            lower = upper;
            upper = swap;
            if (upper == lower) {
                if (upper != UINT32_MAX) ++upper;
                else --lower;
            }
        }
        expected = reference(occupancy, lower, upper, before);
        active = before;
        CHECK(regulenta_queue_hysteresis_state_u32(occupancy, lower, upper,
                                                    &active));
        CHECK(active == expected);
    }

    active = true;
    CHECK(!regulenta_queue_hysteresis_state_u32(4u, 5u, 5u, &active));
    CHECK(active);
    CHECK(!regulenta_queue_hysteresis_state_u32(4u, 6u, 5u, &active));
    CHECK(active);
    CHECK(!regulenta_queue_hysteresis_state_u32(0u, 0u, 1u, NULL));
    return EXIT_SUCCESS;
}
