#ifndef RM_STATE_MAJORITY3_U32_H
#define RM_STATE_MAJORITY3_U32_H
#include <stdbool.h>
#include <stdint.h>
/* Categorical consensus: report a value occurring at least twice. */
bool pc_state_majority3_u32(uint32_t a,uint32_t b,uint32_t c,uint32_t *majority,bool *has_majority);
#endif
