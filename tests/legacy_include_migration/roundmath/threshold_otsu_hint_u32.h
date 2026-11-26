#ifndef RM_THRESHOLD_OTSU_HINT_U32_H
#define RM_THRESHOLD_OTSU_HINT_U32_H

#include <stdbool.h>
#include <stdint.h>

/* Experiment contract: fixed 256-bin uint32 histogram. Return the smallest
 * cut t (0..254) maximizing exact Otsu between-class variance. Samples > t
 * belong to the upper class. False for nulls or no valid two-class cut; the
 * output must not alias a histogram bin. False for nulls, aliasing, or no
 * valid two-class cut; the output is unchanged on failure. */
bool pc_threshold_otsu_hint_u32(const uint32_t histogram[256],
                                uint32_t *threshold_out);

#endif
