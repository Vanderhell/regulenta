#ifndef RM_PID_TUNE_ZN_PID_Q_H
#define RM_PID_TUNE_ZN_PID_Q_H
#include <stdbool.h>
#include <stdint.h>
/* Q16.16 standard-form PID: Kp=3/5 Ku, Ti=Pu/2, Td=Pu/8. */
bool pc_pid_tune_zn_pid_q(int32_t ku_q16_16, int32_t pu_q16_16,
                          int32_t *kp_q16_16, int32_t *ti_q16_16,
                          int32_t *td_q16_16);
#endif
