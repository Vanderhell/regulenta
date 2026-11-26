#include <regulenta/threshold_triangle_hint_u32.h>

#include <inttypes.h>
#include <stdio.h>

int main(void)
{
    uint32_t histogram[256];
    uint32_t threshold = 0u;
    unsigned i;
    for (;;) {
        int first = scanf("%" SCNu32, &histogram[0]);
        if (first == EOF) return 0;
        if (first != 1) return 2;
        for (i = 1u; i < 256u; ++i) {
            if (scanf("%" SCNu32, &histogram[i]) != 1) return 2;
        }
        if (regulenta_threshold_triangle_hint_u32(histogram, &threshold)) {
            printf("1 %" PRIu32 "\n", threshold);
        } else {
            puts("0 0");
        }
    }
}
