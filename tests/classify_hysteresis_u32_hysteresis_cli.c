#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>
#include <regulenta/classify_hysteresis_u32.h>
int main(void) {
    unsigned n, i, current;
    uint32_t delta, scores[8];
    uint8_t next;
    while (scanf("%u %u %" SCNu32, &n, &current, &delta) == 3) {
        if (n < 2u || n > 8u) return 2;
        for (i = 0u; i < n; ++i) {
            if (scanf("%" SCNu32, &scores[i]) != 1) return 3;
        }
        if (!regulenta_classify_hysteresis_u32(scores, (uint8_t)n,
                                        (uint8_t)current, delta, &next)) {
            return 4;
        }
        printf("%u\n", (unsigned)next);
    }
    return 0;
}
