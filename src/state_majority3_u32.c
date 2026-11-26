#include <regulenta/state_majority3_u32.h>
bool regulenta_state_majority3_u32(uint32_t a,uint32_t b,uint32_t c,uint32_t*out,bool*has){if(!out||!has)return false;if(a==b){*out=a;*has=true;}else if(a==c){*out=a;*has=true;}else if(b==c){*out=b;*has=true;}else{*has=false;}return true;}
