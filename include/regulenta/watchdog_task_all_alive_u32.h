#ifndef REGULENTA_WATCHDOG_TASK_ALL_ALIVE_U32_H
#define REGULENTA_WATCHDOG_TASK_ALL_ALIVE_U32_H

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Fail closed for an empty required mask; ignore alive bits outside required. */
bool regulenta_watchdog_task_all_alive_u32(uint32_t required_mask,
                                    uint32_t alive_mask);


#ifdef __cplusplus
} /* extern "C" */
#endif

#endif
