#include <regulenta/threshold_sensitivity_q.h>

#include <inttypes.h>
#include <stdio.h>

int main(void)
{
    uint32_t tp;
    uint32_t fn;
    unsigned bits;
    int32_t result;
    int scanned;

    while ((scanned = scanf("%" SCNu32 " %" SCNu32 " %u", &tp, &fn,
                             &bits)) == 3) {
        result = INT32_C(1234567);
        if (regulenta_threshold_sensitivity_q(tp, fn, bits, &result)) {
            (void)printf("1 %" PRId32 "\n", result);
        } else {
            (void)printf("0 %" PRId32 "\n", result);
        }
    }
    return scanned == EOF ? 0 : 1;
}
