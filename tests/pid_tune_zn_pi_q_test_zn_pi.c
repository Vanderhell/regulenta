#include <regulenta/pid_tune_zn_pi_q.h>
#include <assert.h>
#include <stdint.h>
int main(void) {
    int32_t kp = 77, ti = 88;
    assert(regulenta_pid_tune_zn_pi_q(10 * 65536, 2 * 65536, &kp, &ti));
    assert(kp == 294912 && ti == 109227);
    assert(regulenta_pid_tune_zn_pi_q(INT32_MAX, INT32_MAX, &kp, &ti));
    assert(kp > 0 && kp <= INT32_MAX && ti > 0 && ti <= INT32_MAX);
    kp = 77; ti = 88;
    assert(!regulenta_pid_tune_zn_pi_q(0, 1, &kp, &ti) && kp == 77 && ti == 88);
    assert(!regulenta_pid_tune_zn_pi_q(1, 0, &kp, &ti) && kp == 77 && ti == 88);
    assert(!regulenta_pid_tune_zn_pi_q(-1, 1, &kp, &ti) && kp == 77 && ti == 88);
    assert(!regulenta_pid_tune_zn_pi_q(1, -1, &kp, &ti) && kp == 77 && ti == 88);
    assert(!regulenta_pid_tune_zn_pi_q(1, 1, 0, &ti) && ti == 88);
    assert(!regulenta_pid_tune_zn_pi_q(1, 1, &kp, 0) && kp == 77);
    assert(!regulenta_pid_tune_zn_pi_q(1, 1, &kp, &kp) && kp == 77);
    return 0;
}
