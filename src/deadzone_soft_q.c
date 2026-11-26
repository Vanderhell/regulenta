#include <regulenta/deadzone_soft_q.h>
#include <stddef.h>

bool regulenta_deadzone_soft_q(int32_t input_raw, int32_t deadzone_raw, int32_t *out_raw)
{
    int32_t result;
    if (out_raw == NULL || deadzone_raw < 0) return false;
    if (input_raw > deadzone_raw) result = input_raw - deadzone_raw;
    else if (input_raw < -deadzone_raw) result = input_raw + deadzone_raw;
    else result = 0;
    *out_raw = result;
    return true;
}
