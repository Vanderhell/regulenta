#ifndef REGULENTA_PID_TUNE_ZN_PI_Q_H
#define REGULENTA_PID_TUNE_ZN_PI_Q_H
#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif
/* Q16.16 standard-form PI: Kp=9/20 Ku, Ti=5/6 Pu; nearest-even. */
bool regulenta_pid_tune_zn_pi_q(int32_t ku_q16_16, int32_t pu_q16_16,
                         int32_t *kp_q16_16, int32_t *ti_q16_16);

#ifdef __cplusplus
} /* extern "C" */
#endif

#endif
