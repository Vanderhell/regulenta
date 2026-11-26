#include <regulenta/debounce_majority_bool.h>
#include <assert.h>
#include <stdint.h>
static uint8_t pop(uint32_t x){uint8_t n=0;while(x){x&=x-1u;++n;}return n;}
int main(void){uint8_t w;for(w=1u;w<=9u;w=(uint8_t)(w+2u)){uint32_t patterns=1u<<w;for(uint32_t p=0;p<patterns;++p){regulenta_debounce_majority_state st={0u,0u};bool stable=false,ready=true;for(uint8_t i=0;i<w;++i){bool sample=((p>>i)&1u)!=0u;assert(regulenta_debounce_majority_bool(&st,w,sample,&stable,&ready));assert(ready==(i+1u==w));}assert(stable==(pop(p)>(uint8_t)(w/2u)));}}
 {regulenta_debounce_majority_state st={0u,0u};bool stable=true,ready=true;for(uint8_t i=0;i<31u;++i)assert(regulenta_debounce_majority_bool(&st,31u,true,&stable,&ready));assert(ready&&stable&&st.history==0x7fffffffu&&st.valid==31u);}
 {regulenta_debounce_majority_state st={0u,0u};bool stable=false,ready=false;assert(!regulenta_debounce_majority_bool(&st,0,true,&stable,&ready));assert(!regulenta_debounce_majority_bool(&st,2,true,&stable,&ready));assert(!regulenta_debounce_majority_bool(&st,32,true,&stable,&ready));st.valid=2;st.history=4;assert(!regulenta_debounce_majority_bool(&st,3,true,&stable,&ready));st.valid=0;st.history=1;assert(!regulenta_debounce_majority_bool(&st,3,true,&stable,&ready));}
 return 0;}