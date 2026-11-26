#include <regulenta/quantize_deadzone_i32.h>
#include <stddef.h>

bool regulenta_quantize_deadzone_i32(int32_t value, int32_t deadzone,
                              int32_t step, int32_t *quantized)
{
    int64_t magnitude, residual, q, r, twice, result_magnitude, result;
    if (quantized == NULL || deadzone < 0 || step <= 0) return false;
    magnitude = value < 0 ? -(int64_t)value : (int64_t)value;
    if (magnitude <= deadzone) {
        *quantized = 0;
        return true;
    }
    residual = magnitude - deadzone;
    q = residual / step;
    r = residual % step;
    twice = r * 2;
    if (twice > step || (twice == step && q % 2 != 0)) ++q;
    result_magnitude = deadzone + q * step;
    result = value < 0 ? -result_magnitude : result_magnitude;
    if (result < INT32_MIN || result > INT32_MAX) return false;
    *quantized = (int32_t)result;
    return true;
}
