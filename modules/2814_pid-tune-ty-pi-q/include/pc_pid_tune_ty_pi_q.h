#ifndef RM_PID_TUNE_TY_PI_Q_H
#define RM_PID_TUNE_TY_PI_Q_H
#include <stdbool.h>
#include <stdint.h>
/* Q16.16 standard-form Tyreus-Luyben PI: Kp=Ku/3.2, Ti=2.2 Pu. */
bool pc_pid_tune_ty_pi_q(int32_t ku_q16_16, int32_t pu_q16_16,
                         int32_t *kp_q16_16, int32_t *ti_q16_16);
#endif
