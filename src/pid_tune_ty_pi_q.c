#include <regulenta/pid_tune_ty_pi_q.h>
#include <stddef.h>

static uint64_t div_round_even(uint64_t n, uint32_t d)
{
    uint64_t q=n/d, r=n%d;
    if(r>d/2u || ((d%2u)==0u && r==d/2u && (q&1u))) ++q;
    return q;
}

bool regulenta_pid_tune_ty_pi_q(int32_t ku_q16_16, int32_t pu_q16_16,
                         int32_t *kp_q16_16, int32_t *ti_q16_16)
{
    uint64_t kp, ti;
    if(kp_q16_16==NULL || ti_q16_16==NULL || kp_q16_16==ti_q16_16 ||
       ku_q16_16<=0 || pu_q16_16<=0) return false;
    kp=div_round_even((uint64_t)(uint32_t)ku_q16_16*5u,16u);
    ti=div_round_even((uint64_t)(uint32_t)pu_q16_16*11u,5u);
    if(ti>(uint64_t)INT32_MAX) return false;
    *kp_q16_16=(int32_t)kp;
    *ti_q16_16=(int32_t)ti;
    return true;
}
