#include <regulenta/backoff_fibonacci_u32.h>
#include <stddef.h>

bool regulenta_backoff_fibonacci_u32(uint32_t retry_index,
                              uint32_t initial_delay,
                              uint32_t maximum_delay,
                              uint32_t *delay)
{
    uint32_t previous;
    uint32_t current;
    uint32_t index;

    if (delay == NULL || initial_delay > maximum_delay) return false;
    if (initial_delay == 0u || initial_delay == maximum_delay ||
        retry_index <= 1u) {
        *delay = initial_delay;
        return true;
    }

    previous = initial_delay;
    current = initial_delay;
    index = 2u;
    while (index <= retry_index && current < maximum_delay) {
        if (previous >= maximum_delay - current) {
            current = maximum_delay;
        } else {
            const uint32_t next = previous + current;
            previous = current;
            current = next;
        }
        ++index;
    }
    *delay = current;
    return true;
}
