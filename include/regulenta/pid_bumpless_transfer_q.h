#ifndef REGULENTA_PID_BUMPLESS_TRANSFER_Q_H
#define REGULENTA_PID_BUMPLESS_TRANSFER_Q_H
#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif
/* Set integral_q so proportional_q + integral_q + derivative_q equals
 * output_q exactly. All values use the same Q scale. Overflow/null fails atomically. */
bool regulenta_pid_bumpless_transfer_q(int32_t output_q, int32_t proportional_q, int32_t derivative_q, int32_t *integral_q);

#ifdef __cplusplus
} /* extern "C" */
#endif

#endif
