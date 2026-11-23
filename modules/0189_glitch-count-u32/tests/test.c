#include "../include/pc_glitch_count_u32.h"
#include <assert.h>
#include <stddef.h>
#include <stdint.h>
int main(void) {
    uint32_t n=0u;
    assert(pc_glitch_count_u32(false,&n) && n==0u);
    assert(pc_glitch_count_u32(true,&n) && n==1u);
    n=UINT32_MAX-1u;
    assert(pc_glitch_count_u32(true,&n) && n==UINT32_MAX);
    assert(pc_glitch_count_u32(true,&n) && n==UINT32_MAX);
    assert(!pc_glitch_count_u32(true,NULL));
    return 0;
}
