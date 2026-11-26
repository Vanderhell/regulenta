#include <regulenta/event_rate_limit_u32.h>
#include <assert.h>
#include <stdint.h>
int main(void) {
    regulenta_event_rate_state s={0u,0u,0u}; bool a=false;
    assert(regulenta_event_rate_limit_u32(&s,100u,10u,2u,&a) && a);
    assert(regulenta_event_rate_limit_u32(&s,101u,10u,2u,&a) && a);
    assert(regulenta_event_rate_limit_u32(&s,109u,10u,2u,&a) && !a);
    assert(regulenta_event_rate_limit_u32(&s,110u,10u,2u,&a) && a && s.accepted_count==1u);
    assert(regulenta_event_rate_limit_u32(&s,UINT32_MAX-2u,10u,1u,&a) && a);
    assert(regulenta_event_rate_limit_u32(&s,8u,10u,1u,&a) && a);
    s.window_start=20u; s.accepted_count=UINT32_MAX; s.initialized=1u;
    assert(regulenta_event_rate_limit_u32(&s,21u,100u,UINT32_MAX,&a) && !a);
    assert(!regulenta_event_rate_limit_u32(&s,0u,0u,1u,&a));
    assert(!regulenta_event_rate_limit_u32(&s,0u,10u,0u,&a));
    assert(!regulenta_event_rate_limit_u32(&s,0u,UINT32_C(0x80000000),1u,&a));
    { regulenta_event_rate_state bad={0u,0u,1u}, old=bad; bool prev=a;
      assert(!regulenta_event_rate_limit_u32(&bad,0u,10u,2u,&a));
      assert(bad.accepted_count==old.accepted_count && a==prev); }
    return 0;
}
