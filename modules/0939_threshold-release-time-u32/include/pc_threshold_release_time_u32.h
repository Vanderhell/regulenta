/* Provisional declaration generated from candidate source; review before release. */
#ifndef PC_COLLECTION2_THRESHOLD_RELEASE_TIME_U32_H
#define PC_COLLECTION2_THRESHOLD_RELEASE_TIME_U32_H
#include <stdbool.h>
#include <stdint.h>
typedef struct pc_threshold_release_state {
    uint32_t release_since;
    uint8_t release_pending;
    bool active;
} pc_threshold_release_state;
bool pc_threshold_release_time_u32(pc_threshold_release_state *state,
                                   uint32_t now, uint32_t delay,
                                   bool threshold);
#endif
