#include <regulenta/hysteresis_symmetric_i32.h>
#include <stddef.h>

bool regulenta_hysteresis_symmetric_i32(int32_t x, int32_t center, uint32_t radius,
                                 bool *active)
{
    int64_t upper, lower;
    bool next;
    if (active == NULL || radius == 0u) return false;
    upper = (int64_t)center + (int64_t)radius;
    lower = (int64_t)center - (int64_t)radius;
    next = *active;
    if (next) {
        if ((int64_t)x <= lower) next = false;
    } else if ((int64_t)x >= upper) {
        next = true;
    }
    *active = next;
    return true;
}
