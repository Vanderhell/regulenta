#ifndef RM_DEBOUNCE_MAJORITY_BOOL_H
#define RM_DEBOUNCE_MAJORITY_BOOL_H
#include <stdbool.h>
#include <stdint.h>
typedef struct { uint32_t history; uint8_t valid; } pc_debounce_majority_state;
/* Sliding odd-width majority window, 1..31 samples; stable is held until full. */
bool pc_debounce_majority_bool(pc_debounce_majority_state *state,
                               uint8_t window, bool sample,
                               bool *stable, bool *ready);
#endif
