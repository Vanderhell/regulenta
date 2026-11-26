#include <regulenta/hysteresis_symmetric_i32.h>
#include <assert.h>
#include <limits.h>
#include <stdint.h>
#include <stddef.h>
int main(void) {
    bool active; int c,r,x,s;
    for(c=-10;c<=10;++c) for(r=1;r<=5;++r) for(x=-12;x<=12;++x) for(s=0;s<=1;++s) {
        bool expected=s!=0; int64_t lo=(int64_t)c-r, hi=(int64_t)c+r;
        if(expected && (int64_t)x<=lo) expected=false;
        else if(!expected && (int64_t)x>=hi) expected=true;
        active=s!=0; assert(regulenta_hysteresis_symmetric_i32(x,c,(uint32_t)r,&active)); assert(active==expected);
    }
    active=false; assert(!regulenta_hysteresis_symmetric_i32(1,0,0,&active) && !active);
    assert(!regulenta_hysteresis_symmetric_i32(0,0,1,NULL));
    active=false; assert(regulenta_hysteresis_symmetric_i32(INT32_MAX,INT32_MAX,1,&active) && !active);
    active=true; assert(regulenta_hysteresis_symmetric_i32(INT32_MIN,INT32_MIN,1,&active) && active);
    active=false; assert(regulenta_hysteresis_symmetric_i32(INT32_MAX,INT32_MIN,UINT32_MAX,&active) && active);
    active=true; assert(regulenta_hysteresis_symmetric_i32(INT32_MIN,INT32_MAX,UINT32_MAX,&active) && !active);
    active=false; for(uint32_t i=0;i<100000u;++i) { int32_t v=(i&1u)?INT32_MAX:INT32_MIN; assert(regulenta_hysteresis_symmetric_i32(v,0,INT32_MAX,&active)); }
    return 0;
}
