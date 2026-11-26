#include <regulenta/backoff_retry_count_fit_u32.h>
#include "internal/backoff_helpers.h"
#include <stddef.h>

bool regulenta_backoff_retry_count_fit_u32(uint32_t base, uint32_t cap,
                                    uint32_t budget,
                                    uint32_t *attempt_count)
{
    uint32_t count = 0u;
    uint32_t remaining = budget;
    if (attempt_count == NULL) return false;
    if (budget == 0u) {
        *attempt_count = 0u;
        return true;
    }
    if (base == 0u || cap == 0u) return false;

    while (count < UINT32_MAX) {
        uint32_t interval;
        if (!regulenta_internal_backoff_cap(base, count, cap, &interval))
            return false;
        if (interval > remaining) {
            *attempt_count = count;
            return true;
        }
        remaining -= interval;
        ++count;
        if (interval == cap) {
            const uint32_t extra = remaining / cap;
            count += extra;
            *attempt_count = count;
            return true;
        }
    }
    *attempt_count = count;
    return true;
}
