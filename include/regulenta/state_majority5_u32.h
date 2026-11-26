#ifndef REGULENTA_STATE_MAJORITY5_U32_H
#define REGULENTA_STATE_MAJORITY5_U32_H
#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif
/* Report a categorical value occurring at least 3 times among five states. */
bool regulenta_state_majority5_u32(uint32_t a,uint32_t b,uint32_t c,uint32_t d,uint32_t e,uint32_t *majority,bool *has_majority);

#ifdef __cplusplus
} /* extern "C" */
#endif

#endif
