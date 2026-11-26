#include <regulenta/control_output_slew_i32.h>
#include <stdint.h>
int32_t regulenta_control_output_slew_i32(int32_t current, int32_t target, uint32_t max_step)
{
    int64_t distance = (int64_t)target - (int64_t)current;
    if (distance > 0) {
        if ((uint64_t)distance <= max_step) return target;
        return (int32_t)((int64_t)current + (int64_t)max_step);
    }
    if (distance < 0) {
        uint64_t magnitude = (uint64_t)(-distance);
        if (magnitude <= max_step) return target;
        return (int32_t)((int64_t)current - (int64_t)max_step);
    }
    return current;
}
