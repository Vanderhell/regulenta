#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <regulenta/retry_backoff_linear_u32.h>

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

static uint32_t reference(uint32_t index, uint32_t initial,
                          uint32_t increment, uint32_t maximum)
{
    uint64_t exact = (uint64_t)initial + (uint64_t)index * increment;
    return exact > maximum ? maximum : (uint32_t)exact;
}

int main(void)
{
    uint32_t actual = UINT32_C(77);
    uint32_t seed = UINT32_C(0x71c4a92d);
    uint32_t i;

    CHECK(regulenta_retry_backoff_linear_u32(0, 10, 5, 100, &actual));
    CHECK(actual == 10);
    CHECK(regulenta_retry_backoff_linear_u32(3, 10, 5, 100, &actual));
    CHECK(actual == 25);
    CHECK(regulenta_retry_backoff_linear_u32(UINT32_MAX, 10, 5, 100, &actual));
    CHECK(actual == 100);
    CHECK(regulenta_retry_backoff_linear_u32(UINT32_MAX, UINT32_MAX, 0,
                                              UINT32_MAX, &actual));
    CHECK(actual == UINT32_MAX);

    for (i = 0; i < UINT32_C(100000); ++i) {
        uint32_t index = next_random(&seed);
        uint32_t initial = next_random(&seed);
        uint32_t increment = next_random(&seed);
        uint32_t maximum = next_random(&seed);
        if (maximum < initial) maximum = initial;
        uint32_t expected = reference(index, initial, increment, maximum);
        CHECK(regulenta_retry_backoff_linear_u32(index, initial, increment,
                                                  maximum, &actual));
        CHECK(actual == expected);
    }

    actual = 77;
    CHECK(!regulenta_retry_backoff_linear_u32(1, 11, 1, 10, &actual));
    CHECK(actual == 77);
    CHECK(!regulenta_retry_backoff_linear_u32(0, 1, 1, 10, NULL));
    return EXIT_SUCCESS;
}
