#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <regulenta/backoff_fibonacci_u32.h>
#include <regulenta/retry_backoff_exponential_u32.h>

#define CHECK(condition) do { if (!(condition)) return __LINE__; } while (0)

static uint32_t next_u32(uint32_t *state)
{
    uint32_t x = *state;
    x ^= x << 13;
    x ^= x >> 17;
    x ^= x << 5;
    *state = x;
    return x;
}

static uint32_t reference_exponential(uint32_t index, uint32_t initial,
                                      uint32_t maximum)
{
    uint64_t value;
    if (initial == 0u || index == 0u) return initial;
    if (index >= 32u) return maximum;
    value = (uint64_t)initial << index;
    return value > maximum ? maximum : (uint32_t)value;
}

static uint32_t reference_fibonacci(uint32_t index, uint32_t initial,
                                    uint32_t maximum)
{
    uint64_t previous, current, i;
    if (initial == 0u || initial == maximum || index <= 1u) return initial;
    previous = initial;
    current = initial;
    for (i = 2u; i <= index && current < maximum; ++i) {
        const uint64_t next = previous + current;
        previous = current;
        current = next > maximum ? maximum : next;
    }
    return (uint32_t)current;
}

static void check_case(uint32_t index, uint32_t initial, uint32_t maximum,
                       int *failure)
{
    uint32_t actual = UINT32_C(0xa5a5a5a5);
    const uint32_t expected_exponential = reference_exponential(
        index, initial, maximum);
    const uint32_t expected_fibonacci = reference_fibonacci(
        index, initial, maximum);
    if (!regulenta_retry_backoff_exponential_u32(
            index, initial, maximum, &actual) ||
        actual != expected_exponential) *failure = 1;
    actual = UINT32_C(0xa5a5a5a5);
    if (!regulenta_backoff_fibonacci_u32(
            index, initial, maximum, &actual) ||
        actual != expected_fibonacci) *failure = 1;
}

int main(void)
{
    static const uint32_t indices[] = {0u, 1u, 2u, 30u, 31u, 32u, 33u,
                                       46u, 47u, 48u, UINT32_MAX};
    static const uint32_t values[] = {0u, 1u, 2u, 3u, UINT32_MAX - 1u,
                                      UINT32_MAX};
    uint32_t seed = UINT32_C(0x6a09e667);
    unsigned iteration;
    size_t i, j, k;
    int failure = 0;
    uint32_t output;

    for (i = 0u; i < sizeof(indices) / sizeof(indices[0]); ++i)
        for (j = 0u; j < sizeof(values) / sizeof(values[0]); ++j)
            for (k = j; k < sizeof(values) / sizeof(values[0]); ++k)
                check_case(indices[i], values[j], values[k], &failure);
    CHECK(failure == 0);

    for (iteration = 0u; iteration < 100000u; ++iteration) {
        const uint32_t index = next_u32(&seed);
        const uint32_t maximum = next_u32(&seed);
        const uint32_t initial = (uint32_t)(
            (uint64_t)next_u32(&seed) % ((uint64_t)maximum + 1u));
        check_case(index, initial, maximum, &failure);
        CHECK(failure == 0);
    }

    output = 71u;
    CHECK(!regulenta_retry_backoff_exponential_u32(0u, 2u, 1u, &output) &&
          output == 71u);
    CHECK(!regulenta_retry_backoff_exponential_u32(0u, 0u, 0u, NULL));
    CHECK(!regulenta_backoff_fibonacci_u32(0u, 2u, 1u, &output) &&
          output == 71u);
    CHECK(!regulenta_backoff_fibonacci_u32(0u, 0u, 0u, NULL));
    return 0;
}
