#ifndef REGULENTA_RETRY_BACKOFF_EXPONENTIAL_U32_H
#define REGULENTA_RETRY_BACKOFF_EXPONENTIAL_U32_H
#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif
/* Return min(initial_delay * 2^retry_index, maximum_delay). The retry index
 * is zero-based; zero initial delay and zero maximum are valid when ordered.
 * If output is null or initial_delay > maximum_delay, return false unchanged. */
bool regulenta_retry_backoff_exponential_u32(uint32_t retry_index,
                                      uint32_t initial_delay,
                                      uint32_t maximum_delay,
                                      uint32_t *delay);

#ifdef __cplusplus
} /* extern "C" */
#endif

#endif
