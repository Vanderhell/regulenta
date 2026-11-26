#ifndef REGULENTA_DEBOUNCE_MAJORITY_BOOL_H
#define REGULENTA_DEBOUNCE_MAJORITY_BOOL_H
#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif
typedef struct { uint32_t history; uint8_t valid; } regulenta_debounce_majority_state;
/* Sliding odd-width majority window, 1..31 samples; stable is held until full. */
bool regulenta_debounce_majority_bool(regulenta_debounce_majority_state *state,
                               uint8_t window, bool sample,
                               bool *stable, bool *ready);

#ifdef __cplusplus
} /* extern "C" */
#endif

#endif
