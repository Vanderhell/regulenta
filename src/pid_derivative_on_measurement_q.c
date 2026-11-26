#include <regulenta/pid_derivative_on_measurement_q.h>
#include <limits.h>
#include <stddef.h>
#include <stdint.h>
bool regulenta_pid_derivative_on_measurement_q(int32_t measurement, int32_t previous_measurement, int32_t gain_q16, uint32_t elapsed_ticks, int32_t *derivative_q16)
{
    int64_t delta, product, numerator;
    uint64_t magnitude, quotient, remainder, twice_remainder;
    int64_t result;
    if (derivative_q16 == NULL || elapsed_ticks == 0u) return false;
    delta = (int64_t)measurement - (int64_t)previous_measurement;
    product = delta * (int64_t)gain_q16;
    numerator = -product;
    magnitude = numerator < 0 ? (uint64_t)(-numerator) : (uint64_t)numerator;
    quotient = magnitude / elapsed_ticks;
    remainder = magnitude % elapsed_ticks;
    twice_remainder = remainder * 2u;
    if (twice_remainder > elapsed_ticks ||
        (twice_remainder == elapsed_ticks && (quotient & 1u) != 0u)) ++quotient;
    result = numerator < 0 ? -(int64_t)quotient : (int64_t)quotient;
    if (result < INT32_MIN || result > INT32_MAX) return false;
    *derivative_q16 = (int32_t)result;
    return true;
}
