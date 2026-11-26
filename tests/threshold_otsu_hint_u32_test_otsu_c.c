#include <regulenta/threshold_otsu_hint_u32.h>
#include <stddef.h>
#include <stdint.h>

#define CHECK(condition) do { if (!(condition)) return __LINE__; } while (0)

int main(void)
{
    uint32_t h[256] = {0u};
    uint32_t result = UINT32_C(0xDEADBEEF);
    CHECK(!regulenta_threshold_otsu_hint_u32(NULL, &result));
    CHECK(result == UINT32_C(0xDEADBEEF));
    CHECK(!regulenta_threshold_otsu_hint_u32(h, NULL));
    CHECK(!regulenta_threshold_otsu_hint_u32(h, &result));
    CHECK(result == UINT32_C(0xDEADBEEF));
    h[0] = 1u; h[1] = 1u;
    CHECK(!regulenta_threshold_otsu_hint_u32(h, &h[0]));
    CHECK(h[0] == 1u);
    h[0] = 0u; h[1] = 0u;

    h[0] = 1u; h[2] = 4u;
    CHECK(regulenta_threshold_otsu_hint_u32(h, &result) && result == 0u);
    h[0] = 0u; h[1] = 2u; h[2] = 0u;
    result = UINT32_C(0xABCDEF01);
    CHECK(!regulenta_threshold_otsu_hint_u32(h, &result));
    CHECK(result == UINT32_C(0xABCDEF01));
    for (size_t i = 0u; i < 256u; ++i) h[i] = 0u;
    h[3] = 2u; h[200] = 5u;
    CHECK(regulenta_threshold_otsu_hint_u32(h, &result) && result == 3u);

    /* Maximum count in every bin exercises full-width totals and moments. */
    for (size_t i = 0u; i < 256u; ++i) h[i] = UINT32_MAX;
    CHECK(regulenta_threshold_otsu_hint_u32(h, &result));
    CHECK(result == 127u); /* symmetric tie: smallest maximizing cut */
    return 0;
}
