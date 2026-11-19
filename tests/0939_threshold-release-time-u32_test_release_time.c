#include "roundmath/pc_threshold_release_time_u32.h"
#include <assert.h>
#include <limits.h>
#include <stdint.h>
#include <stddef.h>
int main(void){pc_threshold_release_state s={0u,0u,false},bad;
 assert(pc_threshold_release_time_u32(&s,10u,5u,true)&&s.active&&!s.release_pending);
 assert(pc_threshold_release_time_u32(&s,11u,5u,false)&&s.active&&s.release_pending);
 assert(pc_threshold_release_time_u32(&s,16u,5u,false)&&!s.active&&!s.release_pending);
 assert(pc_threshold_release_time_u32(&s,20u,5u,true)&&s.active);
 assert(pc_threshold_release_time_u32(&s,21u,5u,false)&&s.release_pending);
 assert(pc_threshold_release_time_u32(&s,24u,5u,true)&&s.active&&!s.release_pending);
 assert(pc_threshold_release_time_u32(&s,UINT32_MAX-2u,5u,false)&&s.release_pending);
 assert(pc_threshold_release_time_u32(&s,1u,5u,false)&&s.active&&s.release_pending);
 assert(pc_threshold_release_time_u32(&s,3u,5u,false)&&!s.active);
 bad=(pc_threshold_release_state){0u,2u,true};s=bad;assert(!pc_threshold_release_time_u32(&s,0u,1u,false)&&s.release_pending==2u);
 bad=(pc_threshold_release_state){0u,1u,false};s=bad;assert(!pc_threshold_release_time_u32(&s,0u,1u,false)&&s.release_pending==1u);
 assert(!pc_threshold_release_time_u32(&s,0u,0u,false));assert(!pc_threshold_release_time_u32(&s,0u,UINT32_C(0x80000000),false));assert(!pc_threshold_release_time_u32(NULL,0u,1u,false));
 s=(pc_threshold_release_state){0u,0u,true};assert(pc_threshold_release_time_u32(&s,0u,5u,false));assert(pc_threshold_release_time_u32(&s,UINT32_C(0x80000001),5u,false)&&s.release_pending&&s.release_since==UINT32_C(0x80000001));
 return 0;}
