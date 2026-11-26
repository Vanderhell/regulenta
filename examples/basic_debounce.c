#include <regulenta/debounce_time_bool.h>

int main(void)
{
    regulenta_debounce_time_state state = {0u, 0u, false};
    bool stable = false;

    if (!regulenta_debounce_time_bool(&state, 100u, 10u, true, &stable)) return 1;
    if (stable) return 1;
    if (!regulenta_debounce_time_bool(&state, 110u, 10u, true, &stable)) return 1;
    return stable ? 0 : 1;
}
