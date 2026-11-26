#ifndef REGULENTA_STATE_MAJORITY3_U32_H
#define REGULENTA_STATE_MAJORITY3_U32_H
#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif
/* Categorical consensus: report a value occurring at least twice. */
bool regulenta_state_majority3_u32(uint32_t a,uint32_t b,uint32_t c,uint32_t *majority,bool *has_majority);

#ifdef __cplusplus
} /* extern "C" */
#endif

#endif
