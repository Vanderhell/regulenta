#include <regulenta/watchdog_task_all_alive_u32.h>

bool regulenta_watchdog_task_all_alive_u32(uint32_t required_mask,
                                    uint32_t alive_mask)
{
    return required_mask != 0u &&
           (alive_mask & required_mask) == required_mask;
}
