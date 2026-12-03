#include <regulenta/pid_tune_zn_pi_q.h>

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#define CHECK(x) do { if (!(x)) { (void)fprintf(stderr, "CHECK failed at %s:%d: %s\n", __FILE__, __LINE__, #x); return EXIT_FAILURE; } } while (0)
int main(void) {
    int32_t kp = 77, ti = 88;
    CHECK(regulenta_pid_tune_zn_pi_q(10 * 65536, 2 * 65536, &kp, &ti));
    CHECK(kp == 294912 && ti == 109227);
    CHECK(regulenta_pid_tune_zn_pi_q(INT32_MAX, INT32_MAX, &kp, &ti));
    CHECK(kp > 0 && kp <= INT32_MAX && ti > 0 && ti <= INT32_MAX);
    kp = 77; ti = 88;
    CHECK(!regulenta_pid_tune_zn_pi_q(0, 1, &kp, &ti) && kp == 77 && ti == 88);
    CHECK(!regulenta_pid_tune_zn_pi_q(1, 0, &kp, &ti) && kp == 77 && ti == 88);
    CHECK(!regulenta_pid_tune_zn_pi_q(-1, 1, &kp, &ti) && kp == 77 && ti == 88);
    CHECK(!regulenta_pid_tune_zn_pi_q(1, -1, &kp, &ti) && kp == 77 && ti == 88);
    CHECK(!regulenta_pid_tune_zn_pi_q(1, 1, 0, &ti) && ti == 88);
    CHECK(!regulenta_pid_tune_zn_pi_q(1, 1, &kp, 0) && kp == 77);
    CHECK(!regulenta_pid_tune_zn_pi_q(1, 1, &kp, &kp) && kp == 77);
    return 0;
}
