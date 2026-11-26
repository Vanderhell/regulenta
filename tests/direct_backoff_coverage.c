#include <regulenta/backoff_deterministic_jitter_u32.h>
#include <regulenta/backoff_retry_count_fit_u32.h>
#include <regulenta/backoff_total_delay_u32.h>
#include <regulenta/watchdog_task_all_alive_u32.h>

#include <limits.h>
#include <stdint.h>
#include <stdio.h>

#define CHECK(condition) do { if (!(condition)) { fprintf(stderr, "failed at %d\n", __LINE__); return 1; } } while (0)

static uint32_t next_random(uint32_t *state)
{
    *state ^= *state << 13u;
    *state ^= *state >> 17u;
    *state ^= *state << 5u;
    return *state;
}

static uint32_t reference_cap(uint32_t base, uint32_t attempt, uint32_t cap)
{
    uint64_t exact;
    if (base >= cap || attempt >= 32u) return cap;
    exact = (uint64_t)base << attempt;
    return exact >= cap ? cap : (uint32_t)exact;
}

static uint32_t reference_mix(uint32_t value)
{
    value = (value ^ (value >> 16u)) * UINT32_C(0x21F0AAAD);
    value = (value ^ (value >> 15u)) * UINT32_C(0x735A2D97);
    return value ^ (value >> 15u);
}

static uint32_t reference_jitter(uint32_t retry, uint32_t base,
                                 uint32_t cap, uint32_t seed)
{
    const uint32_t bound = reference_cap(base, retry, cap);
    const uint32_t counter = seed + retry * UINT32_C(0x9E3779B9);
    const uint32_t mixed = reference_mix(counter + UINT32_C(0x9E3779B9));
    return (uint32_t)(((uint64_t)mixed * bound) >> 32u);
}

static uint64_t reference_retry_fit(uint32_t base, uint32_t cap,
                                   uint32_t budget)
{
    uint64_t used = 0u;
    uint64_t count = 0u;
    uint32_t i;
    for (i = 0u; i < 32u; ++i) {
        const uint32_t interval = reference_cap(base, i, cap);
        if (used + interval > budget) return count;
        used += interval;
        ++count;
        if (interval == cap) return count + (budget - used) / cap;
    }
    return count;
}

static uint64_t reference_total(uint32_t base, uint32_t attempts, uint32_t cap)
{
    uint64_t total = 0u;
    uint32_t i;
    for (i = 0u; i < attempts; ++i) total += reference_cap(base, i, cap);
    return total;
}

int main(void)
{
    uint32_t seed = UINT32_C(0x8e31da47);
    uint32_t output = 77u;
    uint32_t i;

    CHECK(!regulenta_backoff_deterministic_jitter_u32(0u, 1u, 1u, 1u, NULL));
    CHECK(regulenta_backoff_deterministic_jitter_u32(UINT32_MAX, 0u, 0u, 4u, &output) && output == 0u);
    for (i = 0u; i < 100000u; ++i) {
        const uint32_t retry = next_random(&seed);
        const uint32_t base = (next_random(&seed) % 100000u) + 1u;
        const uint32_t cap = (next_random(&seed) % 1000000u) + 1u;
        const uint32_t random_seed = next_random(&seed);
        const uint32_t expected = reference_jitter(retry, base, cap, random_seed);
        CHECK(regulenta_backoff_deterministic_jitter_u32(retry, base, cap, random_seed, &output));
        CHECK(output == expected && output < reference_cap(base, retry, cap));
    }

    output = UINT32_C(0x12345678);
    CHECK(!regulenta_backoff_retry_count_fit_u32(0u, 1u, 1u, &output));
    CHECK(output == UINT32_C(0x12345678));
    CHECK(!regulenta_backoff_retry_count_fit_u32(1u, 1u, 1u, NULL));
    CHECK(regulenta_backoff_retry_count_fit_u32(0u, 0u, 0u, &output) && output == 0u);
    CHECK(regulenta_backoff_retry_count_fit_u32(1u, 1u, UINT32_MAX, &output) && output == UINT32_MAX);
    seed = UINT32_C(0x73c0a591);
    for (i = 0u; i < 100000u; ++i) {
        const uint32_t base = (next_random(&seed) % 500u) + 1u;
        const uint32_t cap = (next_random(&seed) % 5000u) + 1u;
        const uint32_t budget = next_random(&seed);
        const uint32_t expected = (uint32_t)reference_retry_fit(base, cap, budget);
        CHECK(regulenta_backoff_retry_count_fit_u32(base, cap, budget, &output));
        CHECK(output == expected);
    }

    output = UINT32_C(0xabcdef01);
    CHECK(!regulenta_backoff_total_delay_u32(0u, 1u, 5u, &output));
    CHECK(output == UINT32_C(0xabcdef01));
    CHECK(!regulenta_backoff_total_delay_u32(1u, 1u, 1u, NULL));
    CHECK(regulenta_backoff_total_delay_u32(0u, 0u, 0u, &output) && output == 0u);
    CHECK(regulenta_backoff_total_delay_u32(1u, UINT32_MAX, 1u, &output) && output == UINT32_MAX);
    CHECK(!regulenta_backoff_total_delay_u32(UINT32_MAX, 2u, UINT32_MAX, &output));
    CHECK(output == UINT32_MAX);
    seed = UINT32_C(0x4ac317e9);
    for (i = 0u; i < 100000u; ++i) {
        const uint32_t base = (next_random(&seed) % 100000u) + 1u;
        const uint32_t cap = (next_random(&seed) % 100000u) + 1u;
        const uint32_t attempts = next_random(&seed) % 64u;
        const uint64_t exact = reference_total(base, attempts, cap);
        if (exact <= UINT32_MAX) {
            CHECK(regulenta_backoff_total_delay_u32(base, attempts, cap, &output));
            CHECK(output == (uint32_t)exact);
        } else {
            output = UINT32_C(0x456789ab);
            CHECK(!regulenta_backoff_total_delay_u32(base, attempts, cap, &output));
            CHECK(output == UINT32_C(0x456789ab));
        }
    }

    CHECK(!regulenta_watchdog_task_all_alive_u32(0u, UINT32_MAX));
    for (i = 0u; i < 100000u; ++i) {
        const uint32_t required = next_random(&seed);
        const uint32_t alive = next_random(&seed);
        const bool expected = required != 0u && (alive & required) == required;
        CHECK(regulenta_watchdog_task_all_alive_u32(required, alive) == expected);
    }
    return 0;
}
