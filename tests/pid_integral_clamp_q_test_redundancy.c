#include "roundmath/control_output_clamp_i32.h"
#include <stdint.h>
#define CHECK(c) do { if (!(c)) return __LINE__; } while (0)
static uint32_t next(uint32_t *s){*s=*s*1664525u+1013904223u;return *s;}
int main(void){uint32_t s=383u;for(uint32_t i=0;i<1000000u;++i){int32_t x=(int32_t)next(&s),a=(int32_t)next(&s),b=(int32_t)next(&s),y,lo=a<b?a:b,hi=a>b?a:b,expected=x<lo?lo:(x>hi?hi:x);CHECK(regulenta_control_output_clamp_i32(x,lo,hi,&y)&&y==expected);}return 0;}
