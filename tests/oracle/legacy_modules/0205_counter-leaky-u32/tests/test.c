#include "../include/pc_counter_leaky_u32.h"
#define assert(e) do { if (!(e)) return __LINE__; } while (0)
int main(void) {
    pc_counter_leaky_u32_state s = {0u,0u,0u,false}; bool ok=false;
    assert(pc_counter_leaky_u32(100u,3u,2u,&s,&ok) && ok && s.level==1u);
    assert(pc_counter_leaky_u32(100u,3u,2u,&s,&ok) && ok && s.level==2u);
    assert(pc_counter_leaky_u32(100u,3u,2u,&s,&ok) && ok && s.level==3u);
    assert(pc_counter_leaky_u32(100u,3u,2u,&s,&ok) && !ok && s.level==3u);
    assert(pc_counter_leaky_u32(101u,3u,2u,&s,&ok) && !ok && s.level==3u && s.leak_remainder==1u);
    assert(pc_counter_leaky_u32(102u,3u,2u,&s,&ok) && ok && s.level==3u && s.leak_remainder==0u);
    assert(pc_counter_leaky_u32(108u,3u,2u,&s,&ok) && ok && s.level==1u && s.leak_remainder==0u);
    { pc_counter_leaky_u32_state w={3u,UINT32_MAX-1u,0u,true};
      assert(pc_counter_leaky_u32(0u,10u,3u,&w,&ok) && ok && w.level==4u && w.leak_remainder==2u); }
    { pc_counter_leaky_u32_state bad={1u,0u,0u,true}, old=bad;
      assert(!pc_counter_leaky_u32(0x80000000u,10u,1u,&bad,&ok));
      assert(bad.level==old.level && bad.last_tick==old.last_tick && bad.leak_remainder==old.leak_remainder); }
    { pc_counter_leaky_u32_state z={0u,0u,0u,false}; ok=true;
      assert(!pc_counter_leaky_u32(5u,0u,1u,&z,&ok) && !z.initialized && ok); }
    { pc_counter_leaky_u32_state z={0u,0u,0u,false};
      assert(!pc_counter_leaky_u32(5u,1u,0u,&z,&ok) && !z.initialized); }
    { pc_counter_leaky_u32_state z={0u,0u,0u,false};
      assert(!pc_counter_leaky_u32(5u,1u,1u,&z,0) && !z.initialized); }
    { pc_counter_leaky_u32_state bad={11u,5u,0u,true}, old=bad; ok=true;
      assert(!pc_counter_leaky_u32(6u,10u,3u,&bad,&ok));
      assert(bad.level==old.level && bad.last_tick==old.last_tick && bad.leak_remainder==old.leak_remainder && ok); }
    { pc_counter_leaky_u32_state bad={1u,5u,3u,true}, old=bad;
      assert(!pc_counter_leaky_u32(6u,10u,3u,&bad,&ok));
      assert(bad.level==old.level && bad.last_tick==old.last_tick && bad.leak_remainder==old.leak_remainder); }
    { pc_counter_leaky_u32_state z={0u,0u,0u,false};
      assert(!pc_counter_leaky_u32(5u,1u,UINT32_MAX,&z,&ok) && !z.initialized); }    return 0;
}



