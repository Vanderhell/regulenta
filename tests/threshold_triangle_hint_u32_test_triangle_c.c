#include <stddef.h>
#include <regulenta/threshold_triangle_hint_u32.h>

#include <stdio.h>
#include <string.h>

#define CHECK(x) do { if (!(x)) { \
    fprintf(stderr, "FAIL line %d: %s\n", __LINE__, #x); return 1; \
} } while (0)

int main(void)
{
    uint32_t h[256] = {0u};
    uint32_t t = 777u;
    CHECK(!regulenta_threshold_triangle_hint_u32(NULL, &t) && t == 777u);
    CHECK(!regulenta_threshold_triangle_hint_u32(h, NULL));
    CHECK(!regulenta_threshold_triangle_hint_u32(h, &t) && t == 777u);

    h[3] = 10u; h[10] = 1u;
    CHECK(regulenta_threshold_triangle_hint_u32(h, &t) && t == 4u);
    CHECK(regulenta_threshold_triangle_hint_u32(h, &h[0]) && h[0] == 4u);
    memset(h, 0, sizeof h); h[245] = 1u; h[252] = 10u; h[255] = 1u;
    CHECK(regulenta_threshold_triangle_hint_u32(h, &t) && t == 251u);
    memset(h, 0, sizeof h); h[0] = 1u; h[5] = 10u; h[10] = 1u;
    CHECK(regulenta_threshold_triangle_hint_u32(h, &t) && t == 4u);
    memset(h, 0, sizeof h); h[171] = UINT32_MAX;
    CHECK(regulenta_threshold_triangle_hint_u32(h, &t) && t == 171u);
    for (t = 0u; t < 256u; ++t) h[t] = 7u;
    CHECK(regulenta_threshold_triangle_hint_u32(h, &t) && t == 255u);
    memset(h, 0, sizeof h); h[0] = UINT32_MAX; h[128] = UINT32_MAX; h[255] = UINT32_MAX;
    CHECK(regulenta_threshold_triangle_hint_u32(h, &t));
    CHECK(t < 255u);
    puts("PASS triangle C boundary cases");
    return 0;
}
