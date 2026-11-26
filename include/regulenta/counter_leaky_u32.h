#ifndef REGULENTA_COUNTER_LEAKY_U32_H
#define REGULENTA_COUNTER_LEAKY_U32_H
#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif
typedef struct {
    uint32_t level;
    uint32_t last_tick;
    uint32_t leak_remainder;
    bool initialized;
} regulenta_counter_leaky_u32_state;
/* Record one unit at now. Returns false only for invalid arguments/state/configuration. */
bool regulenta_counter_leaky_u32(uint32_t now, uint32_t capacity, uint32_t leak_interval,
                          regulenta_counter_leaky_u32_state *state, bool *admitted);

#ifdef __cplusplus
} /* extern "C" */
#endif

#endif
