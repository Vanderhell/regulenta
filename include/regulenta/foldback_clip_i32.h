#ifndef REGULENTA_FOLDBACK_CLIP_I32_H
#define REGULENTA_FOLDBACK_CLIP_I32_H
#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif
/* Triangle-wave foldback, period 4*limit; requires limit>0. */
bool regulenta_foldback_clip_i32(int32_t input,int32_t limit,int32_t *out);

#ifdef __cplusplus
} /* extern "C" */
#endif

#endif
