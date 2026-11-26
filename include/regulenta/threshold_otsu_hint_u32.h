#ifndef REGULENTA_THRESHOLD_OTSU_HINT_U32_H
#define REGULENTA_THRESHOLD_OTSU_HINT_U32_H

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* For a fixed 256-bin uint32 histogram, return the smallest
 * cut t (0..254) maximizing exact Otsu between-class variance. Samples > t
 * belong to the upper class. Return false for null pointers, an empty or
 * single-class histogram, or output aliasing a histogram bin. On failure,
 * leave *threshold_out unchanged. */
bool regulenta_threshold_otsu_hint_u32(const uint32_t histogram[256],
                                uint32_t *threshold_out);


#ifdef __cplusplus
} /* extern "C" */
#endif

#endif
