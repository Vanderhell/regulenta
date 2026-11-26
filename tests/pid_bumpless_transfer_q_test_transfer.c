#include <regulenta/pid_bumpless_transfer_q.h>
#include <limits.h>
#include <stdint.h>
#include <stddef.h>
#define CHECK(c) do { if (!(c)) return __LINE__; } while (0)
int main(void){int32_t i=55;CHECK(regulenta_pid_bumpless_transfer_q(100,30,10,&i)&&i==60);CHECK((int64_t)30+i+10==100);CHECK(regulenta_pid_bumpless_transfer_q(INT32_MIN,INT32_MIN,0,&i)&&i==0);i=55;CHECK(!regulenta_pid_bumpless_transfer_q(INT32_MAX,INT32_MIN,INT32_MAX,&i)&&i==55);CHECK(!regulenta_pid_bumpless_transfer_q(0,0,0,NULL));return 0;}
