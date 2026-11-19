#ifndef RM_SPLITMIX32_STEP_H
#define RM_SPLITMIX32_STEP_H
#include <stdint.h>
typedef struct {
    uint32_t state;
    uint32_t output;
} pc_splitmix32_result;
/* Advance a 32-bit Weyl state by 0x9E3779B9 and mix the new state. */
pc_splitmix32_result pc_splitmix32_step(uint32_t state);
#endif
