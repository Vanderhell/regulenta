#include <regulenta/deadzone_soft_q.h>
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

static int check_case(int32_t input, int32_t deadzone)
{
    int64_t expected;
    int32_t actual = 123;
    if (deadzone < 0) {
        if (regulenta_deadzone_soft_q(input, deadzone, &actual) || actual != 123) return 1;
        return 0;
    }
    if ((int64_t)input > deadzone) expected = (int64_t)input - deadzone;
    else if ((int64_t)input < -(int64_t)deadzone) expected = (int64_t)input + deadzone;
    else expected = 0;
    if (!regulenta_deadzone_soft_q(input, deadzone, &actual) || actual != (int32_t)expected) return 2;
    return 0;
}

int main(void)
{
    static const int32_t values[] = { INT32_MIN, INT32_MIN + 1, -1, 0, 1, INT32_MAX - 1, INT32_MAX };
    static const int32_t zones[] = { 0, 1, 2, INT32_MAX - 1, INT32_MAX };
    uint32_t seed = UINT32_C(0x6D2B79F5);
    size_t i, j;

    for (i = 0u; i < sizeof values / sizeof values[0]; ++i)
        for (j = 0u; j < sizeof zones / sizeof zones[0]; ++j)
            CHECK(check_case(values[i], zones[j]) == 0);
    CHECK(check_case(7, -1) == 0);
    CHECK(!regulenta_deadzone_soft_q(7, 1, NULL));

    for (i = 0u; i < 100000u; ++i) {
        int32_t input = (int32_t)next_u32(&seed);
        int32_t zone = (int32_t)(next_u32(&seed) & UINT32_C(0x7FFFFFFF));
        CHECK(check_case(input, zone) == 0);
    }
    return 0;
}
