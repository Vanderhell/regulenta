#ifndef RM_TIMEOUT_BACKOFF_CAP_U32_H
#define RM_TIMEOUT_BACKOFF_CAP_U32_H
#include <stdbool.h>
#include <stdint.h>
/* Return min(base*2^attempt, cap), mapping arithmetic overflow to cap. */
bool pc_timeout_backoff_cap_u32(uint32_t base, uint32_t attempt,
                                uint32_t cap, uint32_t *delay);
#endif
