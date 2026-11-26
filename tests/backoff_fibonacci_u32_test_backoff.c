#include <regulenta/backoff_fibonacci_u32.h>
#include <stdint.h>

#define CHECK(x) do { if (!(x)) return __LINE__; } while (0)
int main(void)
{
    uint32_t value = 77u;
    static const uint32_t expected[] = {10u, 10u, 20u, 30u, 50u, 80u};
    for (uint32_t i = 0u; i < (uint32_t)(sizeof(expected) / sizeof(expected[0])); ++i) {
        CHECK(regulenta_backoff_fibonacci_u32(i, 10u, 100u, &value));
        CHECK(value == expected[i]);
    }
    CHECK(regulenta_backoff_fibonacci_u32(46u, 1u, UINT32_MAX, &value) &&
          value == UINT32_C(2971215073));
    CHECK(regulenta_backoff_fibonacci_u32(47u, 1u, UINT32_MAX, &value) &&
          value == UINT32_MAX);
    CHECK(regulenta_backoff_fibonacci_u32(48u, 1u, UINT32_MAX, &value) &&
          value == UINT32_MAX);
    CHECK(regulenta_backoff_fibonacci_u32(UINT32_MAX, 1u, UINT32_MAX, &value) &&
          value == UINT32_MAX);
    CHECK(regulenta_backoff_fibonacci_u32(UINT32_MAX, 0u, UINT32_MAX, &value) &&
          value == 0u);
    value = 77u;
    CHECK(!regulenta_backoff_fibonacci_u32(2u, 101u, 100u, &value) && value == 77u);
    CHECK(!regulenta_backoff_fibonacci_u32(0u, 1u, 100u, 0));
    return 0;
}
