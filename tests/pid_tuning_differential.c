#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <regulenta/pid_tune_ty_pi_q.h>
#include <regulenta/pid_tune_ty_pid_q.h>
#include <regulenta/pid_tune_zn_pi_q.h>
#include <regulenta/pid_tune_zn_pid_q.h>

#define CHECK(condition) do { if (!(condition)) return __LINE__; } while (0)

static uint32_t next_u32(uint32_t *state)
{
    uint32_t x = *state;
    x ^= x << 13;
    x ^= x >> 17;
    x ^= x << 5;
    *state = x;
    return x;
}

/* Independent exact nearest-even quotient oracle: binary-search the rounded
 * result using exact products, then compare the distances to adjacent values. */
static uint64_t reference_round_ratio(uint64_t value, uint32_t numerator,
                                     uint32_t denominator)
{
    const uint64_t scaled = value * numerator;
    uint64_t low = 0u;
    uint64_t high = scaled + 1u;
    uint64_t remainder;
    const uint64_t upper_distance_base = denominator;

    while (low + 1u < high) {
        const uint64_t middle = low + (high - low) / 2u;
        if (middle * denominator <= scaled) low = middle;
        else high = middle;
    }
    remainder = scaled - low * denominator;
    if (remainder > upper_distance_base - remainder ||
        (remainder == upper_distance_base - remainder && (low & 1u) != 0u))
        ++low;
    return low;
}

static bool reference_ty_pi(int32_t ku, int32_t pu,
                            uint64_t *kp, uint64_t *ti)
{
    if (ku <= 0 || pu <= 0) return false;
    *kp = reference_round_ratio((uint32_t)ku, 5u, 16u);
    *ti = reference_round_ratio((uint32_t)pu, 11u, 5u);
    return *ti <= INT32_MAX;
}

static bool reference_ty_pid(int32_t ku, int32_t pu,
                             uint64_t *kp, uint64_t *ti, uint64_t *td)
{
    if (ku <= 0 || pu <= 0) return false;
    *kp = reference_round_ratio((uint32_t)ku, 5u, 11u);
    *ti = reference_round_ratio((uint32_t)pu, 11u, 5u);
    *td = reference_round_ratio((uint32_t)pu, 10u, 63u);
    return *kp != 0u && *ti <= INT32_MAX && *td != 0u;
}

static bool reference_zn_pi(int32_t ku, int32_t pu,
                            uint64_t *kp, uint64_t *ti)
{
    if (ku <= 0 || pu <= 0) return false;
    *kp = reference_round_ratio((uint32_t)ku, 9u, 20u);
    *ti = reference_round_ratio((uint32_t)pu, 5u, 6u);
    return true;
}

static bool reference_zn_pid(int32_t ku, int32_t pu,
                             uint64_t *kp, uint64_t *ti, uint64_t *td)
{
    if (ku <= 0 || pu <= 0) return false;
    *kp = reference_round_ratio((uint32_t)ku, 3u, 5u);
    *ti = reference_round_ratio((uint32_t)pu, 1u, 2u);
    *td = reference_round_ratio((uint32_t)pu, 1u, 8u);
    return *ti != 0u && *td != 0u;
}

static void check_case(int32_t ku, int32_t pu, int *failure)
{
    int32_t kp = 71, ti = 72, td = 73;
    uint64_t rkp = 0u, rti = 0u, rtd = 0u;
    bool expected, actual;

    expected = reference_ty_pi(ku, pu, &rkp, &rti);
    actual = regulenta_pid_tune_ty_pi_q(ku, pu, &kp, &ti);
    if (actual != expected || (actual &&
        (kp != (int32_t)rkp || ti != (int32_t)rti)) ||
        (!actual && (kp != 71 || ti != 72))) *failure = 1;

    kp = 71; ti = 72; td = 73;
    expected = reference_ty_pid(ku, pu, &rkp, &rti, &rtd);
    actual = regulenta_pid_tune_ty_pid_q(ku, pu, &kp, &ti, &td);
    if (actual != expected || (actual &&
        (kp != (int32_t)rkp || ti != (int32_t)rti || td != (int32_t)rtd)) ||
        (!actual && (kp != 71 || ti != 72 || td != 73))) *failure = 1;

    kp = 71; ti = 72;
    expected = reference_zn_pi(ku, pu, &rkp, &rti);
    actual = regulenta_pid_tune_zn_pi_q(ku, pu, &kp, &ti);
    if (actual != expected || (actual &&
        (kp != (int32_t)rkp || ti != (int32_t)rti)) ||
        (!actual && (kp != 71 || ti != 72))) *failure = 1;

    kp = 71; ti = 72; td = 73;
    expected = reference_zn_pid(ku, pu, &rkp, &rti, &rtd);
    actual = regulenta_pid_tune_zn_pid_q(ku, pu, &kp, &ti, &td);
    if (actual != expected || (actual &&
        (kp != (int32_t)rkp || ti != (int32_t)rti || td != (int32_t)rtd)) ||
        (!actual && (kp != 71 || ti != 72 || td != 73))) *failure = 1;
}

int main(void)
{
    static const int32_t values[] = {INT32_MIN, -1, 0, 1, 2, 5, 10,
                                     INT32_MAX / 2, INT32_MAX};
    uint32_t seed = UINT32_C(0x1f83d9ab);
    unsigned iteration;
    size_t i, j;
    int failure = 0;
    int32_t kp = 11, td = 13;

    for (i = 0u; i < sizeof(values) / sizeof(values[0]); ++i)
        for (j = 0u; j < sizeof(values) / sizeof(values[0]); ++j)
            check_case(values[i], values[j], &failure);
    CHECK(failure == 0);

    for (iteration = 0u; iteration < 100000u; ++iteration) {
        const int32_t ku = (int32_t)(next_u32(&seed) & (uint32_t)INT32_MAX);
        const int32_t pu = (int32_t)(next_u32(&seed) & (uint32_t)INT32_MAX);
        check_case(ku, pu, &failure);
        CHECK(failure == 0);
    }

    CHECK(!regulenta_pid_tune_ty_pi_q(1, 1, &kp, &kp) && kp == 11);
    CHECK(!regulenta_pid_tune_ty_pid_q(1, 1, &kp, &kp, &td) && kp == 11 && td == 13);
    CHECK(!regulenta_pid_tune_zn_pi_q(1, 1, &kp, &kp) && kp == 11);
    CHECK(!regulenta_pid_tune_zn_pid_q(1, 1, &kp, &kp, &td) && kp == 11 && td == 13);
    return 0;
}
