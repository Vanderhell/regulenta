#include <regulenta/threshold_release_time_u32.h>
#include <assert.h>
#include <limits.h>
#include <stdint.h>
#include <stddef.h>
int main(void){regulenta_threshold_release_state s={0u,0u,false},bad;
 assert(regulenta_threshold_release_time_u32(&s,10u,5u,true)&&s.active&&!s.release_pending);
 assert(regulenta_threshold_release_time_u32(&s,11u,5u,false)&&s.active&&s.release_pending);
 assert(regulenta_threshold_release_time_u32(&s,16u,5u,false)&&!s.active&&!s.release_pending);
 assert(regulenta_threshold_release_time_u32(&s,20u,5u,true)&&s.active);
 assert(regulenta_threshold_release_time_u32(&s,21u,5u,false)&&s.release_pending);
 assert(regulenta_threshold_release_time_u32(&s,24u,5u,true)&&s.active&&!s.release_pending);
 assert(regulenta_threshold_release_time_u32(&s,UINT32_MAX-2u,5u,false)&&s.release_pending);
 assert(regulenta_threshold_release_time_u32(&s,1u,5u,false)&&s.active&&s.release_pending);
 assert(regulenta_threshold_release_time_u32(&s,3u,5u,false)&&!s.active);
 bad=(regulenta_threshold_release_state){0u,2u,true};s=bad;assert(!regulenta_threshold_release_time_u32(&s,0u,1u,false)&&s.release_pending==2u);
 bad=(regulenta_threshold_release_state){0u,1u,false};s=bad;assert(!regulenta_threshold_release_time_u32(&s,0u,1u,false)&&s.release_pending==1u);
 assert(!regulenta_threshold_release_time_u32(&s,0u,0u,false));assert(!regulenta_threshold_release_time_u32(&s,0u,UINT32_C(0x80000000),false));assert(!regulenta_threshold_release_time_u32(NULL,0u,1u,false));
 s=(regulenta_threshold_release_state){0u,0u,true};assert(regulenta_threshold_release_time_u32(&s,0u,5u,false));assert(regulenta_threshold_release_time_u32(&s,UINT32_C(0x80000001),5u,false)&&s.release_pending&&s.release_since==UINT32_C(0x80000001));
 return 0;}
