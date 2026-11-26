#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <regulenta/state_majority3_u32.h>
int main(void){for(uint32_t a=0;a<8;a++)for(uint32_t b=0;b<8;b++)for(uint32_t c=0;c<8;c++){uint32_t out=UINT32_MAX;bool has=false;bool expected=(a==b||a==c||b==c);uint32_t val=a==b||a==c?a:b;if(!regulenta_state_majority3_u32(a,b,c,&out,&has)||has!=expected||(has&&out!=val)||(!has&&out!=UINT32_MAX))return 1;}uint32_t out=123;bool has=true;if(!regulenta_state_majority3_u32(0,UINT32_MAX,0x80000000u,&out,&has)||out!=123||has)return 2;if(regulenta_state_majority3_u32(1,2,3,NULL,&has)||regulenta_state_majority3_u32(1,2,3,&out,NULL))return 3;puts("all 512 triples over 0..7, boundary values, no-majority and invalid preservation PASS");return 0;}
