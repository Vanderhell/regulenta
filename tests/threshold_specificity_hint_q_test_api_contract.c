#include <regulenta/threshold_specificity_hint_q.h>

#include <stddef.h>
#include <stdint.h>

int main(void)
{
    int32_t out = INT32_C(123);

    if (!regulenta_threshold_specificity_hint_q(1u, 7u, 2u, &out) || out != 0) return 1;
    if (!regulenta_threshold_specificity_hint_q(3u, 5u, 2u, &out) || out != 2) return 2;
    out = INT32_C(123);
    if (regulenta_threshold_specificity_hint_q(0u, 0u, 16u, &out) || out != 123) return 3;
    if (regulenta_threshold_specificity_hint_q(1u, 1u, 31u, &out) || out != 123) return 4;
    if (regulenta_threshold_specificity_hint_q(1u, 1u, 16u, NULL)) return 5;
    if (!regulenta_threshold_specificity_hint_q(UINT32_MAX, UINT32_MAX, 30u, &out) ||
        out != (INT32_C(1) << 29)) return 6;
    return 0;
}
