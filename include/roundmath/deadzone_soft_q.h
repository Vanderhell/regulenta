#ifndef RM_DEADZONE_SOFT_Q_EXPERIMENT_H
#define RM_DEADZONE_SOFT_Q_EXPERIMENT_H
#include <stdbool.h>
#include <stdint.h>
bool pc_deadzone_soft_q_experiment(int32_t input_raw, int32_t deadzone_raw, int32_t *out_raw);
#endif
