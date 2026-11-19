#ifndef RM_CLASSIFY_HYSTERESIS_U32_H
#define RM_CLASSIFY_HYSTERESIS_U32_H
#include <stdbool.h>
#include <stdint.h>
#define RM_CLASSIFY_HYSTERESIS_MAX_CLASSES 8u
/* Keep current_class unless another score exceeds it by at least
 * min_switch_delta. Ties retain current; equal challenger scores choose
 * lowest input index. Counts are 2..8. Invalid input preserves next_class. */
bool pc_classify_hysteresis_u32(const uint32_t *scores, uint8_t count,
                                uint8_t current_class,
                                uint32_t min_switch_delta,
                                uint8_t *next_class);
#endif
