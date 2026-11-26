#include <regulenta/pid_bumpless_transfer_q.h>
#include <limits.h>
#include <stddef.h>
#include <stdint.h>
bool regulenta_pid_bumpless_transfer_q(int32_t output_q, int32_t proportional_q, int32_t derivative_q, int32_t *integral_q)
{
    int64_t result;
    if (integral_q == NULL) return false;
    result = (int64_t)output_q - (int64_t)proportional_q - (int64_t)derivative_q;
    if (result < INT32_MIN || result > INT32_MAX) return false;
    *integral_q = (int32_t)result;
    return true;
}
