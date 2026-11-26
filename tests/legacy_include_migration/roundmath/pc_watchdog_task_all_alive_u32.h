#ifndef RM_WATCHDOG_TASK_ALL_ALIVE_U32_H
#define RM_WATCHDOG_TASK_ALL_ALIVE_U32_H

#include <stdbool.h>
#include <stdint.h>

/* Fail closed for an empty required mask; ignore alive bits outside required. */
bool pc_watchdog_task_all_alive_u32(uint32_t required_mask,
                                    uint32_t alive_mask);

#endif
