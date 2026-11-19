#ifndef RM_QUEUE_HYSTERESIS_STATE_U32_H
#define RM_QUEUE_HYSTERESIS_STATE_U32_H
#include <stdbool.h>
#include <stdint.h>
bool pc_queue_hysteresis_state_u32(uint32_t occupancy, uint32_t lower,
                                   uint32_t upper, bool *active);
#endif
