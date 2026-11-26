#ifndef RM_BACKOFF_TOTAL_DELAY_U32_H
#define RM_BACKOFF_TOTAL_DELAY_U32_H
#include <stdbool.h>
#include <stdint.h>

/* Sum the first attempt_count zero-based capped binary-backoff intervals.
 * A zero count is valid and returns zero even when base/cap are zero.
 * For a nonzero count, base and cap must be nonzero. On uint32 overflow or
 * invalid input, return false without modifying total_delay. */
bool pc_backoff_total_delay_u32(uint32_t base, uint32_t attempt_count,
                                uint32_t cap, uint32_t *total_delay);

#endif
