#ifndef REGULENTA_BACKOFF_RETRY_COUNT_FIT_U32_H
#define REGULENTA_BACKOFF_RETRY_COUNT_FIT_U32_H
#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Maximum number of zero-based capped-binary-backoff intervals fitting budget.
 * Zero budget is valid and returns zero. For positive budget, base and cap
 * must be nonzero. Null output/invalid input returns false without writing. */
bool regulenta_backoff_retry_count_fit_u32(uint32_t base, uint32_t cap,
                                    uint32_t budget,
                                    uint32_t *attempt_count);


#ifdef __cplusplus
} /* extern "C" */
#endif

#endif
