#include <regulenta/pid_tune_ty_pi_q.h>

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#define CHECK(x) do { if (!(x)) { (void)fprintf(stderr, "CHECK failed at %s:%d: %s\n", __FILE__, __LINE__, #x); return EXIT_FAILURE; } } while (0)
int main(void){
 int32_t kp=77,ti=88;
 CHECK(regulenta_pid_tune_ty_pi_q(10*65536,2*65536,&kp,&ti));
 CHECK(kp==204800 && ti==288358);
 kp=77;ti=88;
 CHECK(!regulenta_pid_tune_ty_pi_q(INT32_MAX,INT32_MAX,&kp,&ti)&&kp==77&&ti==88);
 CHECK(regulenta_pid_tune_ty_pi_q(1,(int32_t)(((int64_t)INT32_MAX*5)/11),&kp,&ti));
 kp=77;ti=88;
 CHECK(!regulenta_pid_tune_ty_pi_q(0,1,&kp,&ti)&&kp==77&&ti==88);
 CHECK(!regulenta_pid_tune_ty_pi_q(1,-1,&kp,&ti)&&kp==77&&ti==88);
 CHECK(!regulenta_pid_tune_ty_pi_q(1,1,0,&ti));
 CHECK(!regulenta_pid_tune_ty_pi_q(1,1,&kp,0));
 CHECK(!regulenta_pid_tune_ty_pi_q(1,1,&kp,&kp)&&kp==77);
 return 0;
}
