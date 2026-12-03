#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <regulenta/retry_backoff_exponential_u32.h>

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

static uint32_t reference(uint32_t index, uint32_t initial, uint32_t maximum)
{
    uint64_t value = initial;
    uint32_t steps = index > 33u ? 33u : index;
    while (steps != 0u && value < maximum) {
        value *= UINT64_C(2);
        if (value > maximum) value = maximum;
        --steps;
    }
    return (uint32_t)value;
}

int main(void)
{
    uint32_t actual = UINT32_C(77);
    uint32_t seed = UINT32_C(0xe63a52b1);
    uint32_t i;

    CHECK(regulenta_retry_backoff_exponential_u32(0, 10, 100, &actual));
    CHECK(actual == 10);
    CHECK(regulenta_retry_backoff_exponential_u32(3, 10, 100, &actual));
    CHECK(actual == 80);
    CHECK(regulenta_retry_backoff_exponential_u32(4, 10, 100, &actual));
    CHECK(actual == 100);
    CHECK(regulenta_retry_backoff_exponential_u32(UINT32_MAX, 1, UINT32_MAX,
                                                  &actual));
    CHECK(actual == UINT32_MAX);
    CHECK(regulenta_retry_backoff_exponential_u32(UINT32_MAX, 0, 0, &actual));
    CHECK(actual == 0);

    for (i = 0; i < UINT32_C(100000); ++i) {
        uint32_t index = next_random(&seed);
        uint32_t initial = next_random(&seed);
        uint32_t maximum = next_random(&seed);
        uint32_t expected;
        if (maximum < initial) maximum = initial;
        expected = reference(index, initial, maximum);
        CHECK(regulenta_retry_backoff_exponential_u32(index, initial, maximum,
                                                       &actual));
        CHECK(actual == expected);
    }

    actual = 77;
    CHECK(!regulenta_retry_backoff_exponential_u32(1, 11, 10, &actual));
    CHECK(actual == 77);
    CHECK(!regulenta_retry_backoff_exponential_u32(0, 1, 10, NULL));
    return EXIT_SUCCESS;
}
