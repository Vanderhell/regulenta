#include <regulenta/queue_hysteresis_state_u32.h>

bool regulenta_queue_hysteresis_state_u32(uint32_t occupancy, uint32_t lower,
                                   uint32_t upper, bool *active)
{
    bool next;
    if (active == 0 || lower >= upper) return false;
    next = *active;
    if (next) {
        if (occupancy <= lower) next = false;
    } else if (occupancy >= upper) {
        next = true;
    }
    *active = next;
    return true;
}
