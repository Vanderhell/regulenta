#ifndef RM_RETRY_BACKOFF_EXPONENTIAL_U32_H
#define RM_RETRY_BACKOFF_EXPONENTIAL_U32_H
#include <stdbool.h>
#include <stdint.h>
bool pc_retry_backoff_exponential_u32(uint32_t retry_index,
                                      uint32_t initial_delay,
                                      uint32_t maximum_delay,
                                      uint32_t *delay);
#endif
