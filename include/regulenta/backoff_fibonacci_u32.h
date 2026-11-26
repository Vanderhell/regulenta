#ifndef REGULENTA_BACKOFF_FIBONACCI_U32_H
#define REGULENTA_BACKOFF_FIBONACCI_U32_H
#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Return a capped Fibonacci retry delay. retry_index is zero-based and the
 * sequence is initial, initial, 2*initial, 3*initial, ... .
 * initial_delay must not exceed maximum_delay. On invalid input, return false
 * without modifying delay. Zero initial/max are valid. */
bool regulenta_backoff_fibonacci_u32(uint32_t retry_index,
                              uint32_t initial_delay,
                              uint32_t maximum_delay,
                              uint32_t *delay);

#ifdef __cplusplus
} /* extern "C" */
#endif

#endif
