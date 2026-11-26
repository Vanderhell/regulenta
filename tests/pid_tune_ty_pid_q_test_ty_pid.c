#include <regulenta/pid_tune_ty_pid_q.h>
#include <assert.h>
#include <stdint.h>
int main(void){
 int32_t kp=7,ti=8,td=9;
 assert(regulenta_pid_tune_ty_pid_q(22*65536,63*65536,&kp,&ti,&td));
 assert(kp==10*65536 && td==10*65536);
 kp=7;ti=8;td=9;
 assert(!regulenta_pid_tune_ty_pid_q(1,4,&kp,&ti,&td)&&kp==7&&ti==8&&td==9);
 assert(!regulenta_pid_tune_ty_pid_q(2,3,&kp,&ti,&td)&&kp==7&&ti==8&&td==9);
 assert(regulenta_pid_tune_ty_pid_q(2,4,&kp,&ti,&td));
 kp=7;ti=8;td=9;
 assert(!regulenta_pid_tune_ty_pid_q(2,INT32_MAX,&kp,&ti,&td)&&kp==7&&ti==8&&td==9);
 assert(!regulenta_pid_tune_ty_pid_q(0,100,&kp,&ti,&td)&&kp==7&&ti==8&&td==9);
 assert(!regulenta_pid_tune_ty_pid_q(100,-1,&kp,&ti,&td)&&kp==7&&ti==8&&td==9);
 assert(!regulenta_pid_tune_ty_pid_q(1,5,0,&ti,&td));
 assert(!regulenta_pid_tune_ty_pid_q(1,5,&kp,0,&td));
 assert(!regulenta_pid_tune_ty_pid_q(1,5,&kp,&ti,0));
 assert(!regulenta_pid_tune_ty_pid_q(1,5,&kp,&kp,&td));
 assert(!regulenta_pid_tune_ty_pid_q(1,5,&kp,&ti,&ti));
 return 0;
}
