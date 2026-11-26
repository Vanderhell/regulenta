#include <stddef.h>
#include <stdint.h>
#include <limits.h>
#include <stdio.h>
#include "pc_deadzone_soft_q.h"
static int check(int32_t x, int32_t d) {
    int32_t y;
    if (!pc_deadzone_soft_q_experiment(x, d, &y)) return 1;
    int64_t ax = x < 0 ? -(int64_t)x : x;
    int64_t expected = ax <= d ? 0 : (x < 0 ? (int64_t)x + d : (int64_t)x - d);
    if (y != expected || (y < 0 ? -(int64_t)y : y) != (ax > d ? ax-d : 0)) return 2;
    if (x != INT32_MIN) { int32_t z; if (!pc_deadzone_soft_q_experiment(-x,d,&z) || z != -y) return 3; }
    return 0;
}
int main(void) {
    unsigned long long n=0;
    for (int32_t d=0; d<=127; ++d) {
        int32_t previous=INT32_MIN;
        for (int32_t x=INT16_MIN; x<=INT16_MAX; ++x) {
            int32_t current;
            if(check(x,d) || !pc_deadzone_soft_q_experiment(x,d,&current) || current<previous) return 1;
            previous=current;
            ++n;
        }
    }
    const int32_t xs[]={INT32_MIN,INT32_MIN+1,-INT32_MAX,-2,-1,0,1,2,INT32_MAX-1,INT32_MAX};
    const int32_t ds[]={0,1,2,INT32_MAX-1,INT32_MAX};
    for(unsigned i=0;i<sizeof xs/sizeof xs[0];++i) for(unsigned j=0;j<sizeof ds/sizeof ds[0];++j) {if(check(xs[i],ds[j]))return 2;++n;}
    int32_t out=77;
    if(pc_deadzone_soft_q_experiment(4,-1,&out)||out!=77)return 3;
    if(pc_deadzone_soft_q_experiment(4,1,NULL))return 4;
    printf("PASS %llu exhaustive and boundary properties; invalid inputs preserve output\n",n);
    return 0;
}
