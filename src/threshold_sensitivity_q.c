#include <regulenta/threshold_sensitivity_q.h>

#include <stddef.h>

bool regulenta_threshold_sensitivity_q(uint32_t true_positive,
                                uint32_t false_negative,
                                unsigned fractional_bits,
                                int32_t *sensitivity_q)
{
    uint64_t total;
    uint64_t numerator;
    uint64_t quotient;
    uint64_t remainder;

    if (sensitivity_q == NULL || fractional_bits > 30u) {
        return false;
    }

    total = (uint64_t)true_positive + (uint64_t)false_negative;
    if (total == 0u) {
        return false;
    }

    numerator = (uint64_t)true_positive << fractional_bits;
    quotient = numerator / total;
    remainder = numerator % total;
    if (remainder > total - remainder ||
        (remainder == total - remainder && (quotient & 1u) != 0u)) {
        ++quotient;
    }

    *sensitivity_q = (int32_t)quotient;
    return true;
}
