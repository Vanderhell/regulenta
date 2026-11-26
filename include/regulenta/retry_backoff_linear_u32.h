#ifndef REGULENTA_RETRY_BACKOFF_LINEAR_U32_H
#define REGULENTA_RETRY_BACKOFF_LINEAR_U32_H
#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif
/* Return min(initial_delay + retry_index * increment, maximum_delay).
 * retry_index is zero-based. Null output or initial_delay > maximum_delay
 * returns false without writing. */
bool regulenta_retry_backoff_linear_u32(uint32_t retry_index,
                                 uint32_t initial_delay,
                                 uint32_t increment,
                                 uint32_t maximum_delay,
                                 uint32_t *delay);

#ifdef __cplusplus
} /* extern "C" */
#endif

#endif
