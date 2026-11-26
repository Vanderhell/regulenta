#include <regulenta/foldback_clip_i32.h>
#include <stddef.h>
#include <stdint.h>

bool regulenta_foldback_clip_i32(int32_t input,int32_t limit,int32_t *out)
{
    int64_t l,period,r,y;
    if(out==NULL||limit<=0)return false;
    l=limit;
    period=4*l;
    r=((int64_t)input+l)%period;
    if(r<0)r+=period;
    y=r<=2*l?r-l:3*l-r;
    *out=(int32_t)y;
    return true;
}
