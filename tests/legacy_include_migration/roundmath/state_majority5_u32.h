#ifndef RM_STATE_MAJORITY5_U32_H
#define RM_STATE_MAJORITY5_U32_H
#include <stdbool.h>
#include <stdint.h>
/* Report a categorical value occurring at least 3 times among five states. */
bool pc_state_majority5_u32(uint32_t a,uint32_t b,uint32_t c,uint32_t d,uint32_t e,uint32_t *majority,bool *has_majority);
#endif
