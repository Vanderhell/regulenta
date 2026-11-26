#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <regulenta/weighted_choice_threshold_u32.h>
int main(void){const uint32_t w[]={2,0,3,1};const uint32_t expected[]={0,0,2,2,2,3};for(uint32_t t=0;t<6;t++){uint32_t i=99;if(!regulenta_weighted_choice_threshold_u32(w,4,t,&i)||i!=expected[t])return 1;}uint32_t i=77;const uint32_t z[]={0,0},over[]={UINT32_MAX,1},one[]={1};if(regulenta_weighted_choice_threshold_u32(z,2,0,&i)||i!=77||regulenta_weighted_choice_threshold_u32(w,4,6,&i)||i!=77||regulenta_weighted_choice_threshold_u32(over,2,0,&i)||i!=77||regulenta_weighted_choice_threshold_u32(NULL,1,0,&i)||regulenta_weighted_choice_threshold_u32(one,0,0,&i)||regulenta_weighted_choice_threshold_u32(one,33,0,&i)||regulenta_weighted_choice_threshold_u32(one,1,0,NULL))return 2;puts("cumulative transition edges, zero buckets, empty/overflow/out-of-range and output preservation PASS");return 0;}
