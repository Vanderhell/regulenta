#include <stdint.h>
#include <stddef.h>
#include <regulenta/classify_hysteresis_u32.h>
int main(void){uint32_t s[2]={1u,2u};uint8_t next=9u;
 if(!regulenta_classify_hysteresis_u32(s,2u,0u,1u,&next)||next!=1u)return 1;
 next=9u;if(!regulenta_classify_hysteresis_u32(s,2u,0u,2u,&next)||next!=0u)return 2;
 next=9u;if(regulenta_classify_hysteresis_u32(s,1u,0u,0u,&next)||next!=9u)return 3;
 if(regulenta_classify_hysteresis_u32(s,9u,0u,0u,&next)||next!=9u)return 4;
 if(regulenta_classify_hysteresis_u32(s,2u,2u,0u,&next)||next!=9u)return 5;
 if(regulenta_classify_hysteresis_u32(NULL,2u,0u,0u,&next)||next!=9u)return 6;
 if(regulenta_classify_hysteresis_u32(s,2u,0u,0u,NULL))return 7;
 return 0;}
