#ifndef REGULENTA_THRESHOLD_TRIANGLE_HINT_U32_H
#define REGULENTA_THRESHOLD_TRIANGLE_HINT_U32_H

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Return the Triangle histogram threshold bin. Bins strictly above it are
 * foreground. Empty histograms fail without modifying *threshold. */
bool regulenta_threshold_triangle_hint_u32(const uint32_t histogram[256],
                                    uint32_t *threshold);


#ifdef __cplusplus
} /* extern "C" */
#endif

#endif
