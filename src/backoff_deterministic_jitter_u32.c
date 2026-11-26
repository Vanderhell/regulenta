#include <regulenta/backoff_deterministic_jitter_u32.h>
#include "internal/backoff_helpers.h"
#include <stddef.h>

bool regulenta_backoff_deterministic_jitter_u32(uint32_t retry_index,
                                         uint32_t base_delay,
                                         uint32_t maximum_delay,
                                         uint32_t seed,
                                         uint32_t *delay)
{
    uint32_t bound;
    if (delay == NULL) return false;
    if (base_delay == 0u || maximum_delay == 0u) {
        *delay = 0u;
        return true;
    }
    if (!regulenta_internal_backoff_cap(base_delay, retry_index, maximum_delay,
                                   &bound)) {
        return false;
    }

    const uint32_t counter_state =
        seed + retry_index * UINT32_C(0x9E3779B9);
    const uint32_t random = regulenta_internal_splitmix32_word(counter_state);
    *delay = (uint32_t)(((uint64_t)random * bound) >> 32u);
    return true;
}
