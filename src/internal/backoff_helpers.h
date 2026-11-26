#ifndef REGULENTA_INTERNAL_BACKOFF_HELPERS_H
#define REGULENTA_INTERNAL_BACKOFF_HELPERS_H

#include <stdbool.h>
#include <stdint.h>

/* Private, standalone helpers shared only by the backoff API units. */
static inline bool regulenta_internal_backoff_cap(uint32_t base,
                                                  uint32_t attempt,
                                                  uint32_t cap,
                                                  uint32_t *delay)
{
    uint32_t result;
    uint32_t scaled;

    if (delay == 0 || base == 0u || cap == 0u) return false;
    if (base >= cap || attempt >= 32u ||
        base > (UINT32_MAX >> attempt)) {
        result = cap;
    } else {
        scaled = base << attempt;
        result = scaled >= cap ? cap : scaled;
    }
    *delay = result;
    return true;
}

static inline uint32_t regulenta_internal_splitmix32_word(uint32_t state)
{
    state += UINT32_C(0x9E3779B9);
    state = (state ^ (state >> 16u)) * UINT32_C(0x21F0AAAD);
    state = (state ^ (state >> 15u)) * UINT32_C(0x735A2D97);
    return state ^ (state >> 15u);
}

#endif
