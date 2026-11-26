#include <regulenta/pid_tune_zn_pid_q.h>
#include <stddef.h>

static uint64_t div_round_even(uint64_t numerator, uint32_t denominator)
{
    uint64_t q = numerator / denominator;
    uint64_t r = numerator % denominator;
    if (r > denominator / 2u ||
        ((denominator % 2u) == 0u && r == denominator / 2u && (q & 1u)))
        ++q;
    return q;
}

bool regulenta_pid_tune_zn_pid_q(int32_t ku_q16_16, int32_t pu_q16_16,
                          int32_t *kp_q16_16, int32_t *ti_q16_16,
                          int32_t *td_q16_16)
{
    int32_t kp, ti, td;
    if (kp_q16_16 == NULL || ti_q16_16 == NULL || td_q16_16 == NULL ||
        kp_q16_16 == ti_q16_16 || kp_q16_16 == td_q16_16 ||
        ti_q16_16 == td_q16_16 || ku_q16_16 <= 0 || pu_q16_16 <= 0)
        return false;
    kp = (int32_t)div_round_even((uint64_t)(uint32_t)ku_q16_16 * 3u, 5u);
    ti = (int32_t)div_round_even((uint64_t)(uint32_t)pu_q16_16, 2u);
    td = (int32_t)div_round_even((uint64_t)(uint32_t)pu_q16_16, 8u);
    if (ti == 0 || td == 0) return false;
    *kp_q16_16 = kp;
    *ti_q16_16 = ti;
    *td_q16_16 = td;
    return true;
}
