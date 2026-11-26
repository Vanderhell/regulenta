#ifndef REGULENTA_GLITCH_COUNT_U32_H
#define REGULENTA_GLITCH_COUNT_U32_H
#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif
/* Add one classified glitch, saturating at UINT32_MAX. */
bool regulenta_glitch_count_u32(bool is_glitch, uint32_t *count);

#ifdef __cplusplus
} /* extern "C" */
#endif

#endif
