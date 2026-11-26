#ifndef REGULENTA_PID_DERIVATIVE_ON_MEASUREMENT_Q_H
#define REGULENTA_PID_DERIVATIVE_ON_MEASUREMENT_Q_H
#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif
/* Return nearest-even Q16 of -(measurement-previous)*gain_q16/elapsed_ticks.
 * gain_q16 is Q16 output-units per measurement-unit per timer tick.
 * Zero elapsed time, null output, or int32 result overflow fails atomically. */
bool regulenta_pid_derivative_on_measurement_q(int32_t measurement, int32_t previous_measurement, int32_t gain_q16, uint32_t elapsed_ticks, int32_t *derivative_q16);

#ifdef __cplusplus
} /* extern "C" */
#endif

#endif
