#include <assert.h>
#include <stdint.h>
#include "../include/pc_retry_backoff_exponential_u32.h"
int main(void){uint32_t d=77;
 assert(pc_retry_backoff_exponential_u32(0,10,100,&d)&&d==10);
 assert(pc_retry_backoff_exponential_u32(3,10,100,&d)&&d==80);
 assert(pc_retry_backoff_exponential_u32(4,10,100,&d)&&d==100);
 assert(pc_retry_backoff_exponential_u32(UINT32_MAX,1,UINT32_MAX,&d)&&d==UINT32_MAX);
 assert(pc_retry_backoff_exponential_u32(UINT32_MAX,0,0,&d)&&d==0);
 d=77;assert(!pc_retry_backoff_exponential_u32(1,11,10,&d)&&d==77);
 assert(!pc_retry_backoff_exponential_u32(0,1,10,0));return 0;}
