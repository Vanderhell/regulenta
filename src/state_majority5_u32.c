#include <regulenta/state_majority5_u32.h>
bool regulenta_state_majority5_u32(uint32_t a,uint32_t b,uint32_t c,uint32_t d,uint32_t e,uint32_t*out,bool*has){if(!out||!has)return false;const uint32_t v[5]={a,b,c,d,e};for(unsigned i=0;i<5u;i++){unsigned n=0;for(unsigned j=0;j<5u;j++)n+=(v[j]==v[i]);if(n>=3u){*out=v[i];*has=true;return true;}}*has=false;return true;}
