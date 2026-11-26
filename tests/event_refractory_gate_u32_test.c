#include <regulenta/event_refractory_gate_u32.h>
#include <assert.h>
#include <stdint.h>
int main(void) {
    regulenta_event_refractory_state s={0u,0u}; bool accepted=true;
    assert(regulenta_event_refractory_gate_u32(&s,10u,5u,false,&accepted) && !accepted && !s.initialized);
    assert(regulenta_event_refractory_gate_u32(&s,10u,5u,true,&accepted) && accepted);
    assert(regulenta_event_refractory_gate_u32(&s,14u,5u,true,&accepted) && !accepted);
    assert(regulenta_event_refractory_gate_u32(&s,15u,5u,true,&accepted) && accepted);
    assert(regulenta_event_refractory_gate_u32(&s,UINT32_MAX-2u,5u,true,&accepted) && !accepted);
    assert(regulenta_event_refractory_gate_u32(&s,2u,5u,true,&accepted) && accepted);
    assert(regulenta_event_refractory_gate_u32(&s,3u,0u,true,&accepted) && accepted);
    { regulenta_event_refractory_state bad={0u,2u}, old=bad; bool prev=accepted;
      assert(!regulenta_event_refractory_gate_u32(&bad,0u,1u,true,&accepted));
      assert(bad.initialized==old.initialized && accepted==prev); }
    assert(!regulenta_event_refractory_gate_u32(&s,0u,UINT32_C(0x80000000),true,&accepted));
    return 0;
}
