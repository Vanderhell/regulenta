#include <regulenta/threshold_specificity_hint_q.h>

#include <stddef.h>

bool regulenta_threshold_specificity_hint_q(uint32_t true_negative,
                                     uint32_t false_positive,
                                     unsigned fractional_bits,
                                     int32_t *specificity_q)
{
    uint64_t total;
    uint64_t numerator;
    uint64_t quotient;
    uint64_t remainder;

    if (specificity_q == NULL || fractional_bits > 30u) {
        return false;
    }

    total = (uint64_t)true_negative + (uint64_t)false_positive;
    if (total == 0u) {
        return false;
    }

    numerator = (uint64_t)true_negative << fractional_bits;
    quotient = numerator / total;
    remainder = numerator % total;
    if (remainder > total - remainder ||
        (remainder == total - remainder && (quotient & 1u) != 0u)) {
        ++quotient;
    }

    *specificity_q = (int32_t)quotient;
    return true;
}
