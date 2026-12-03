#include <regulenta/hysteresis_symmetric_i32.h>
#include <limits.h>
#include <stdint.h>
#include <stdio.h>

#define CHECK(x) do { if (!(x)) { fprintf(stderr, "FAIL %s:%d: %s\n", __FILE__, __LINE__, #x); return 1; } } while (0)

static uint32_t next_u32(uint32_t *state)
{
    *state = *state * UINT32_C(1664525) + UINT32_C(1013904223);
    return *state;
}

static int32_t as_i32(uint32_t value)
{
    if (value <= (uint32_t)INT32_MAX) return (int32_t)value;
    return (int32_t)(-(int64_t)(UINT32_MAX - value + 1u));
}

static bool reference_step(int32_t x, int32_t center, uint32_t radius, bool active)
{
    const int64_t lower = (int64_t)center - (int64_t)radius;
    const int64_t upper = (int64_t)center + (int64_t)radius;
    if (active && (int64_t)x <= lower) return false;
    if (!active && (int64_t)x >= upper) return true;
    return active;
}

int main(void)
{
    uint32_t seed = UINT32_C(0x93251a7d), iteration;
    bool active = false;
    bool expected;
    int32_t value;

    for (int32_t center = -10; center <= 10; ++center) {
        for (uint32_t radius = 1u; radius <= 5u; ++radius) {
            for (int32_t x = -12; x <= 12; ++x) {
                for (unsigned initial = 0u; initial <= 1u; ++initial) {
                    active = initial != 0u;
                    expected = reference_step(x, center, radius, active);
                    CHECK(regulenta_hysteresis_symmetric_i32(x, center, radius, &active));
                    CHECK(active == expected);
                }
            }
        }
    }

    active = false;
    CHECK(!regulenta_hysteresis_symmetric_i32(1, 0, 0u, &active) && !active);
    CHECK(!regulenta_hysteresis_symmetric_i32(0, 0, 1u, NULL));
    active = false;
    CHECK(regulenta_hysteresis_symmetric_i32(11, 10, 1u, &active) && active);
    active = false;
    CHECK(regulenta_hysteresis_symmetric_i32(9, 10, 1u, &active) && !active);
    active = true;
    CHECK(regulenta_hysteresis_symmetric_i32(9, 10, 1u, &active) && !active);
    active = true;
    CHECK(regulenta_hysteresis_symmetric_i32(11, 10, 1u, &active) && active);
    active = false;
    CHECK(regulenta_hysteresis_symmetric_i32(INT32_MAX, INT32_MAX, 1u, &active) && !active);
    active = true;
    CHECK(regulenta_hysteresis_symmetric_i32(INT32_MIN, INT32_MIN, 1u, &active) && active);
    active = false;
    CHECK(regulenta_hysteresis_symmetric_i32(INT32_MAX, INT32_MIN, UINT32_MAX, &active) && active);
    active = true;
    CHECK(regulenta_hysteresis_symmetric_i32(INT32_MIN, INT32_MAX, UINT32_MAX, &active) && !active);

    for (iteration = 0u; iteration < 100000u; ++iteration) {
        const int32_t x = as_i32(next_u32(&seed));
        const int32_t center = as_i32(next_u32(&seed));
        const uint32_t radius = next_u32(&seed);
        const bool initial = (next_u32(&seed) & 1u) != 0u;
        value = x;
        active = initial;
        expected = reference_step(x, center, radius, initial);
        CHECK(regulenta_hysteresis_symmetric_i32(value, center, radius, &active));
        CHECK(active == expected);
    }
    return 0;
}
