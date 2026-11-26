#ifndef REGULENTA_WEIGHTED_CHOICE_THRESHOLD_U32_H
#define REGULENTA_WEIGHTED_CHOICE_THRESHOLD_U32_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif
/* Select first positive-weight bucket containing threshold in [0,total), n=1..32. */
bool regulenta_weighted_choice_threshold_u32(const uint32_t *weights,size_t count,uint32_t threshold,uint32_t *index);

#ifdef __cplusplus
} /* extern "C" */
#endif

#endif
