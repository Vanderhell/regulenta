#ifndef RM_FOLDBACK_CLIP_I32_EXPERIMENT_H
#define RM_FOLDBACK_CLIP_I32_EXPERIMENT_H
#include <stdbool.h>
#include <stdint.h>
/* Triangle-wave foldback, period 4*limit; requires limit>0. */
bool pc_foldback_clip_i32_experiment(int32_t input,int32_t limit,int32_t *out);
#endif
