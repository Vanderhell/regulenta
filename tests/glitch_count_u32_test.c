#include <regulenta/glitch_count_u32.h>
#include <assert.h>
#include <stdint.h>
#include <stddef.h>
int main(void) {
    uint32_t n=0u;
    assert(regulenta_glitch_count_u32(false,&n) && n==0u);
    assert(regulenta_glitch_count_u32(true,&n) && n==1u);
    n=UINT32_MAX-1u;
    assert(regulenta_glitch_count_u32(true,&n) && n==UINT32_MAX);
    assert(regulenta_glitch_count_u32(true,&n) && n==UINT32_MAX);
    assert(!regulenta_glitch_count_u32(true,NULL));
    return 0;
}
