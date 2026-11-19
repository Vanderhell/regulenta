#ifndef RM_GLITCH_COUNT_U32_H
#define RM_GLITCH_COUNT_U32_H
#include <stdbool.h>
#include <stdint.h>
/* Add one classified glitch, saturating at UINT32_MAX. */
bool pc_glitch_count_u32(bool is_glitch, uint32_t *count);
#endif
