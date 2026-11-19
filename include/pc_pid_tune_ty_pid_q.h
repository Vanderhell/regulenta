#ifndef RM_PID_TUNE_TY_PID_Q_H
#define RM_PID_TUNE_TY_PID_Q_H
#include <stdbool.h>
#include <stdint.h>
/* Q16.16 standard-form Tyreus-Luyben PID: Kp=5/11 Ku, Ti=11/5 Pu, Td=10/63 Pu. */
bool pc_pid_tune_ty_pid_q(int32_t ku_q16_16, int32_t pu_q16_16,
                          int32_t *kp_q16_16, int32_t *ti_q16_16,
                          int32_t *td_q16_16);
#endif
