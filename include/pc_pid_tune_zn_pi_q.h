#ifndef RM_PID_TUNE_ZN_PI_Q_H
#define RM_PID_TUNE_ZN_PI_Q_H
#include <stdbool.h>
#include <stdint.h>
/* Q16.16 standard-form PI: Kp=9/20 Ku, Ti=5/6 Pu; nearest-even. */
bool pc_pid_tune_zn_pi_q(int32_t ku_q16_16, int32_t pu_q16_16,
                         int32_t *kp_q16_16, int32_t *ti_q16_16);
#endif
