#include <regulenta/pid_tune_zn_pid_q.h>
#include <assert.h>
#include <stdint.h>
int main(void) {
    int32_t kp=7, ti=8, td=9;
    assert(regulenta_pid_tune_zn_pid_q(10*65536, 8*65536, &kp, &ti, &td));
    assert(kp==6*65536 && ti==4*65536 && td==65536);
    kp=7; ti=8; td=9;
    assert(!regulenta_pid_tune_zn_pid_q(1, 4, &kp, &ti, &td));
    assert(kp==7 && ti==8 && td==9);
    assert(regulenta_pid_tune_zn_pid_q(1, 5, &kp, &ti, &td));
    assert(kp==1 && ti==2 && td==1);
    assert(regulenta_pid_tune_zn_pid_q(INT32_MAX, INT32_MAX, &kp, &ti, &td));
    assert(kp>0 && ti>0 && td>0);
    kp=7; ti=8; td=9;
    assert(!regulenta_pid_tune_zn_pid_q(0, 100, &kp, &ti, &td));
    assert(kp==7 && ti==8 && td==9);
    assert(!regulenta_pid_tune_zn_pid_q(100, -1, &kp, &ti, &td));
    assert(kp==7 && ti==8 && td==9);
    assert(!regulenta_pid_tune_zn_pid_q(1, 5, 0, &ti, &td));
    assert(!regulenta_pid_tune_zn_pid_q(1, 5, &kp, 0, &td));
    assert(!regulenta_pid_tune_zn_pid_q(1, 5, &kp, &ti, 0));
    assert(!regulenta_pid_tune_zn_pid_q(1, 5, &kp, &kp, &td));
    assert(!regulenta_pid_tune_zn_pid_q(1, 5, &kp, &ti, &ti));
    return 0;
}
