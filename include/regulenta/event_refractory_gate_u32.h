#ifndef REGULENTA_EVENT_REFRACTORY_GATE_U32_H
#define REGULENTA_EVENT_REFRACTORY_GATE_U32_H
#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif
typedef struct { uint32_t last_allowed; uint8_t initialized; } regulenta_event_refractory_state;
/* Gate event notifications; first event passes, later events need refractory ticks. */
bool regulenta_event_refractory_gate_u32(regulenta_event_refractory_state *state,
                                  uint32_t now, uint32_t refractory,
                                  bool event, bool *accepted);

#ifdef __cplusplus
} /* extern "C" */
#endif

#endif
