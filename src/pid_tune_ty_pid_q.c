#include <regulenta/pid_tune_ty_pid_q.h>
#include <stddef.h>

static uint64_t div_round_even(uint64_t n, uint32_t d)
{
    uint64_t q=n/d, r=n%d;
    if(r>d/2u || ((d%2u)==0u && r==d/2u && (q&1u))) ++q;
    return q;
}

bool regulenta_pid_tune_ty_pid_q(int32_t ku_q16_16, int32_t pu_q16_16,
                          int32_t *kp_q16_16, int32_t *ti_q16_16,
                          int32_t *td_q16_16)
{
    uint64_t kp, ti, td;
    if(kp_q16_16==NULL || ti_q16_16==NULL || td_q16_16==NULL ||
       kp_q16_16==ti_q16_16 || kp_q16_16==td_q16_16 || ti_q16_16==td_q16_16 ||
       ku_q16_16<=0 || pu_q16_16<=0) return false;
    kp=div_round_even((uint64_t)(uint32_t)ku_q16_16*5u,11u);
    ti=div_round_even((uint64_t)(uint32_t)pu_q16_16*11u,5u);
    td=div_round_even((uint64_t)(uint32_t)pu_q16_16*10u,63u);
    if(kp==0u || ti>(uint64_t)INT32_MAX || td==0u) return false;
    *kp_q16_16=(int32_t)kp;
    *ti_q16_16=(int32_t)ti;
    *td_q16_16=(int32_t)td;
    return true;
}
