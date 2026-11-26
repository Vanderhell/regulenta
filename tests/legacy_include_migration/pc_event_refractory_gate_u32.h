#ifndef RM_EVENT_REFRACTORY_GATE_U32_H
#define RM_EVENT_REFRACTORY_GATE_U32_H
#include <stdbool.h>
#include <stdint.h>
typedef struct { uint32_t last_allowed; uint8_t initialized; } pc_event_refractory_state;
/* Gate event notifications; first event passes, later events need refractory ticks. */
bool pc_event_refractory_gate_u32(pc_event_refractory_state *state,
                                  uint32_t now, uint32_t refractory,
                                  bool event, bool *accepted);
#endif
