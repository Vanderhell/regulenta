#include <regulenta/queue_hysteresis_state_u32.h>
#include <assert.h>
#include <stdint.h>
int main(void) {
    bool active = false;
    assert(!regulenta_queue_hysteresis_state_u32(0u, 5u, 5u, &active) && !active);
    assert(regulenta_queue_hysteresis_state_u32(10u, 5u, 10u, &active) && active);
    assert(regulenta_queue_hysteresis_state_u32(6u, 5u, 10u, &active) && active);
    assert(regulenta_queue_hysteresis_state_u32(5u, 5u, 10u, &active) && !active);
    active = false;
    assert(regulenta_queue_hysteresis_state_u32(UINT32_MAX, UINT32_MAX-1u, UINT32_MAX, &active) && active);
    assert(!regulenta_queue_hysteresis_state_u32(0u, 0u, 1u, 0));
    return 0;
}
