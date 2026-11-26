#ifndef RM_RETRY_BACKOFF_LINEAR_U32_H
#define RM_RETRY_BACKOFF_LINEAR_U32_H
#include <stdbool.h>
#include <stdint.h>
bool pc_retry_backoff_linear_u32(uint32_t retry_index,
                                 uint32_t initial_delay,
                                 uint32_t increment,
                                 uint32_t maximum_delay,
                                 uint32_t *delay);
#endif
