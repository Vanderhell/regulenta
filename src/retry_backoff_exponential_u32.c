#include <regulenta/retry_backoff_exponential_u32.h>
#include <stddef.h>
bool regulenta_retry_backoff_exponential_u32(uint32_t retry_index,
                                      uint32_t initial_delay,
                                      uint32_t maximum_delay,
                                      uint32_t *delay)
{
    if (delay == NULL || initial_delay > maximum_delay) return false;
    if (initial_delay == 0u || retry_index == 0u) {
        *delay = initial_delay;
    } else if (retry_index >= 32u ||
               initial_delay > (maximum_delay >> retry_index)) {
        *delay = maximum_delay;
    } else {
        *delay = initial_delay << retry_index;
    }
    return true;
}
