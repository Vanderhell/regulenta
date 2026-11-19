#include "pc_backoff_deterministic_jitter_u32.h"
#include "roundmath/splitmix32_step.h"
#include "roundmath/timeout_backoff_cap_u32.h"
#include <stddef.h>

bool pc_backoff_deterministic_jitter_u32(uint32_t retry_index,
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
    if (!pc_timeout_backoff_cap_u32(base_delay, retry_index, maximum_delay,
                                   &bound)) {
        return false;
    }

    const uint32_t counter_state =
        seed + retry_index * UINT32_C(0x9E3779B9);
    const pc_splitmix32_result random =
        pc_splitmix32_step(counter_state);
    *delay = (uint32_t)(((uint64_t)random.output * bound) >> 32u);
    return true;
}
