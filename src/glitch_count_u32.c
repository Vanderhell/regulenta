#include <regulenta/glitch_count_u32.h>
#include <stddef.h>
bool regulenta_glitch_count_u32(bool is_glitch, uint32_t *count)
{
    if (count == NULL) return false;
    if (is_glitch && *count != UINT32_MAX) ++*count;
    return true;
}
