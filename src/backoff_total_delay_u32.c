#include <regulenta/backoff_total_delay_u32.h>
#include "internal/backoff_helpers.h"
#include <stddef.h>

bool regulenta_backoff_total_delay_u32(uint32_t base, uint32_t attempt_count,
                                uint32_t cap, uint32_t *total_delay)
{
    uint32_t sum = 0u;
    uint32_t index = 0u;
    uint32_t interval;

    if (total_delay == NULL) return false;
    if (attempt_count == 0u) {
        *total_delay = 0u;
        return true;
    }
    if (base == 0u || cap == 0u) return false;

    while (index < attempt_count) {
        uint32_t remaining;
        if (!regulenta_internal_backoff_cap(base, index, cap, &interval))
            return false;
        if (interval > UINT32_MAX - sum) return false;
        sum += interval;
        ++index;
        if (index == attempt_count) break;
        if (interval == cap) {
            remaining = attempt_count - index;
            if (remaining > (UINT32_MAX - sum) / cap) return false;
            sum += remaining * cap;
            break;
        }
    }
    *total_delay = sum;
    return true;
}
