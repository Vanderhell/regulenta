#include <regulenta/threshold_specificity_hint_q.h>

#include <inttypes.h>
#include <stdio.h>

int main(void)
{
    uint32_t tn;
    uint32_t fp;
    unsigned bits;
    int32_t result;
    int scanned;

    while ((scanned = scanf("%" SCNu32 " %" SCNu32 " %u", &tn, &fp,
                             &bits)) == 3) {
        result = INT32_C(1234567);
        if (regulenta_threshold_specificity_hint_q(tn, fp, bits, &result)) {
            (void)printf("1 %" PRId32 "\n", result);
        } else {
            (void)printf("0 %" PRId32 "\n", result);
        }
    }
    return scanned == EOF ? 0 : 1;
}
