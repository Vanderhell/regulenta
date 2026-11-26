#ifndef REGULENTA_BACKOFF_DETERMINISTIC_JITTER_U32_H
#define REGULENTA_BACKOFF_DETERMINISTIC_JITTER_U32_H
#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Deterministic full-jitter retry delay. The capped binary bound is
 * min(base_delay * 2^retry_index, maximum_delay). A counter-derived
 * SplitMix32 word seeded by (seed,retry_index) maps the delay into
 * [0,bound) by multiply-high. Equal arguments yield equal delays.
 * Zero base/cap are valid; null delay returns false without writing. */
bool regulenta_backoff_deterministic_jitter_u32(uint32_t retry_index,
                                         uint32_t base_delay,
                                         uint32_t maximum_delay,
                                         uint32_t seed,
                                         uint32_t *delay);

#ifdef __cplusplus
} /* extern "C" */
#endif

#endif
