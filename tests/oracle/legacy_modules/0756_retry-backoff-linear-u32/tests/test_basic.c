#include <assert.h>
#include <stdint.h>
#include "../include/pc_retry_backoff_linear_u32.h"
int main(void){uint32_t d=77;
 assert(pc_retry_backoff_linear_u32(0,10,5,100,&d)&&d==10);
 assert(pc_retry_backoff_linear_u32(3,10,5,100,&d)&&d==25);
 assert(pc_retry_backoff_linear_u32(UINT32_MAX,10,5,100,&d)&&d==100);
 assert(pc_retry_backoff_linear_u32(UINT32_MAX,UINT32_MAX,0,UINT32_MAX,&d)&&d==UINT32_MAX);
 d=77;assert(!pc_retry_backoff_linear_u32(1,11,1,10,&d)&&d==77);
 assert(!pc_retry_backoff_linear_u32(1,1,1,10,0));return 0;}
