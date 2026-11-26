#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>
#include <regulenta/classify_hysteresis_u32.h>
static uint32_t rng(uint32_t *s){*s^=*s<<13;*s^=*s>>17;*s^=*s<<5;return *s;}
int main(void){uint32_t state=UINT32_C(0x4494),scores[8],delta,checksum=0;uint8_t current=0,next;unsigned step,i;
 for(step=0;step<1000000u;step++){for(i=0;i<8u;i++)scores[i]=rng(&state);delta=rng(&state);if(!regulenta_classify_hysteresis_u32(scores,8u,current,delta,&next))return 2;if(scores[next]<scores[current])return 3;current=next;checksum=checksum*UINT32_C(1664525)+current+UINT32_C(1013904223);}
 printf("steps=1000000 state=%" PRIu32 " current=%u checksum=%" PRIu32 "\n",state,(unsigned)current,checksum);return 0;}
