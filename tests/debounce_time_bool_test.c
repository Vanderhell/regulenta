#include <regulenta/debounce_time_bool.h>
#include <assert.h>
#include <stdint.h>

int main(void) {
    regulenta_debounce_time_state s = {0u,0u,false}; bool stable=false;
    assert(regulenta_debounce_time_bool(&s, 10u, 5u, true, &stable) && !stable);
    assert(regulenta_debounce_time_bool(&s, 14u, 5u, true, &stable) && !stable);
    assert(regulenta_debounce_time_bool(&s, 15u, 5u, true, &stable) && stable);
    assert(!s.pending_valid);
    assert(regulenta_debounce_time_bool(&s, UINT32_MAX-2u, 5u, false, &stable));
    assert(regulenta_debounce_time_bool(&s, 1u, 5u, false, &stable) && stable);
    assert(regulenta_debounce_time_bool(&s, 2u, 5u, false, &stable) && !stable);
    assert(regulenta_debounce_time_bool(&s, 3u, 5u, true, &stable) && !stable && s.pending_valid);
    assert(regulenta_debounce_time_bool(&s, 4u, 5u, false, &stable) && !stable && !s.pending_valid);
    assert(regulenta_debounce_time_bool(&s, 5u, 5u, true, &stable));
    assert(regulenta_debounce_time_bool(&s, UINT32_C(0x80000006), 5u, true, &stable) && !stable);
    assert(s.pending_since==UINT32_C(0x80000006));
    { regulenta_debounce_time_state bad={0u,2u,false}, before=bad; bool old=stable;
      assert(!regulenta_debounce_time_bool(&bad,0u,1u,true,&stable));
      assert(bad.pending_valid==before.pending_valid && stable==old); }
    assert(!regulenta_debounce_time_bool(&s,0u,0u,true,&stable));
    assert(!regulenta_debounce_time_bool(&s,0u,UINT32_C(0x80000000),true,&stable));
    return 0;
}
