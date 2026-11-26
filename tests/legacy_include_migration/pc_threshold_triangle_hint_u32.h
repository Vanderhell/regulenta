#ifndef RM_THRESHOLD_TRIANGLE_HINT_U32_H
#define RM_THRESHOLD_TRIANGLE_HINT_U32_H

#include <stdbool.h>
#include <stdint.h>

/* Return the Triangle histogram threshold bin. Bins strictly above it are
 * foreground. Empty histograms fail without modifying *threshold. */
bool pc_threshold_triangle_hint_u32(const uint32_t histogram[256],
                                    uint32_t *threshold);

#endif
