#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <regulenta/classify_hysteresis_u32.h>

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

/* Independent two-pass model: find the global maximum, retain the current
 * class if it ties for maximum, otherwise select the first global maximum. */
static uint8_t reference_class(const uint32_t *scores, uint8_t count,
                              uint8_t current, uint32_t delta)
{
    uint32_t maximum = scores[0];
    uint8_t first_maximum = 0u;
    uint8_t i;
    for (i = 1u; i < count; ++i) {
        if (scores[i] > maximum) {
            maximum = scores[i];
            first_maximum = i;
        }
    }
    if (scores[current] == maximum || maximum - scores[current] < delta)
        return current;
    return first_maximum;
}

static void check_case(const uint32_t *scores, uint8_t count,
                       uint8_t current, uint32_t delta, int *failure)
{
    uint8_t actual = UINT8_C(0xa5);
    const uint8_t expected = reference_class(scores, count, current, delta);
    if (!regulenta_classify_hysteresis_u32(scores, count, current,
                                           delta, &actual) ||
        actual != expected) *failure = 1;
}

int main(void)
{
    uint32_t seed = UINT32_C(0xbb67ae85);
    unsigned iteration;
    uint8_t count, current, i;
    uint32_t scores[REGULENTA_CLASSIFY_HYSTERESIS_MAX_CLASSES];
    int failure = 0;
    uint8_t output;

    /* Exhaustive score arrays over a small domain, all current states and
     * switch thresholds for counts 2..4. */
    for (count = 2u; count <= 4u; ++count) {
        uint32_t combinations = UINT32_C(1) << (2u * count);
        uint32_t code;
        for (code = 0u; code < combinations; ++code) {
            uint32_t value = code;
            for (i = 0u; i < count; ++i) {
                scores[i] = value & 3u;
                value >>= 2;
            }
            for (current = 0u; current < count; ++current)
                for (i = 0u; i <= 4u; ++i)
                    check_case(scores, count, current, i, &failure);
        }
    }
    CHECK(failure == 0);

    for (iteration = 0u; iteration < 100000u; ++iteration) {
        count = (uint8_t)(2u + next_u32(&seed) % 7u);
        current = (uint8_t)(next_u32(&seed) % count);
        for (i = 0u; i < count; ++i) scores[i] = next_u32(&seed);
        check_case(scores, count, current, next_u32(&seed), &failure);
        CHECK(failure == 0);
    }

    output = UINT8_C(0x5a);
    CHECK(!regulenta_classify_hysteresis_u32(scores, 1u, 0u, 0u, &output) &&
          output == UINT8_C(0x5a));
    CHECK(!regulenta_classify_hysteresis_u32(scores, 9u, 0u, 0u, &output) &&
          output == UINT8_C(0x5a));
    CHECK(!regulenta_classify_hysteresis_u32(scores, 2u, 2u, 0u, &output) &&
          output == UINT8_C(0x5a));
    CHECK(!regulenta_classify_hysteresis_u32(NULL, 2u, 0u, 0u, &output) &&
          output == UINT8_C(0x5a));
    CHECK(!regulenta_classify_hysteresis_u32(scores, 2u, 0u, 0u, NULL));
    return 0;
}
