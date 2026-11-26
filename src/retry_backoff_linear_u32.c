#include <regulenta/retry_backoff_linear_u32.h>
#include <stddef.h>
bool regulenta_retry_backoff_linear_u32(uint32_t retry_index,
                                 uint32_t initial_delay,
                                 uint32_t increment,
                                 uint32_t maximum_delay,
                                 uint32_t *delay)
{
    if (delay == NULL || initial_delay > maximum_delay) return false;
    uint32_t room = maximum_delay - initial_delay;
    if (increment != 0u && retry_index > room / increment) {
        *delay = maximum_delay;
    } else {
        *delay = initial_delay + retry_index * increment;
    }
    return true;
}
