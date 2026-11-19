#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include "pc_state_majority5_u32.h"
int main(void){for(uint32_t a=0;a<4;a++)for(uint32_t b=0;b<4;b++)for(uint32_t c=0;c<4;c++)for(uint32_t d=0;d<4;d++)for(uint32_t e=0;e<4;e++){uint32_t x[5]={a,b,c,d,e},out=UINT32_MAX;bool has=false;uint32_t expected=0;bool found=false;for(unsigned i=0;i<5;i++){unsigned n=0;for(unsigned j=0;j<5;j++)n+=(x[j]==x[i]);if(n>=3){expected=x[i];found=true;break;}}if(!pc_state_majority5_u32(a,b,c,d,e,&out,&has)||has!=found||(has&&out!=expected)||(!has&&out!=UINT32_MAX))return 1;}uint32_t out=99;bool has=true;if(!pc_state_majority5_u32(1,2,3,4,5,&out,&has)||has||out!=99)return 2;if(!pc_state_majority5_u32(UINT32_MAX,0,UINT32_MAX,1,UINT32_MAX,&out,&has)||!has||out!=UINT32_MAX)return 3;if(pc_state_majority5_u32(0,0,0,0,0,NULL,&has)||pc_state_majority5_u32(0,0,0,0,0,&out,NULL))return 4;puts("1024 exhaustive tuples over 0..3, strict threshold, uint32 boundaries and invalid preservation PASS");return 0;}
