#include <regulenta/foldback_clip_i32.h>
#include <limits.h>
#include <stdint.h>
#include <stddef.h>

#define CHECK(condition) do { if (!(condition)) return __LINE__; } while (0)

static uint32_t next_u32(uint32_t *state)
{
    *state ^= *state << 13u;
    *state ^= *state >> 17u;
    *state ^= *state << 5u;
    return *state;
}

static int check_case(int32_t input, int32_t limit)
{
    int32_t actual = 456;
    int64_t period, phase, displacement, absolute_displacement, expected;
    if (limit <= 0) {
        if (regulenta_foldback_clip_i32(input, limit, &actual) || actual != 456) return 1;
        return 0;
    }
    period = INT64_C(4) * limit;
    phase = ((int64_t)input + limit) % period;
    if (phase < 0) phase += period;
    displacement = phase - INT64_C(2) * limit;
    absolute_displacement = displacement < 0 ? -displacement : displacement;
    expected = (int64_t)limit - absolute_displacement;
    if (!regulenta_foldback_clip_i32(input, limit, &actual) || actual != (int32_t)expected) return 2;
    return 0;
}

int main(void)
{
    static const int32_t values[] = { INT32_MIN, INT32_MIN + 1, -9, -4, -1, 0, 1, 4, 9, INT32_MAX - 1, INT32_MAX };
    static const int32_t limits[] = { -1, 0, 1, 2, 3, 4, INT32_MAX };
    uint32_t seed = UINT32_C(0xC001D00D);
    size_t i, j;

    for (i = 0u; i < sizeof values / sizeof values[0]; ++i)
        for (j = 0u; j < sizeof limits / sizeof limits[0]; ++j)
            CHECK(check_case(values[i], limits[j]) == 0);
    CHECK(!regulenta_foldback_clip_i32(1, 1, NULL));

    for (i = 0u; i < 100000u; ++i) {
        int32_t input = (int32_t)next_u32(&seed);
        int32_t limit = (int32_t)(next_u32(&seed) & UINT32_C(0x7FFFFFFF));
        if (limit == 0) limit = 1;
        CHECK(check_case(input, limit) == 0);
    }
    return 0;
}
