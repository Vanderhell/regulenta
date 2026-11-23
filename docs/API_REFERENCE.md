# Regulenta API Reference

## Scope and source of truth

This inventory is extracted from the public `include/` headers. It repeats the declaration and adjacent header description so consumers can locate each primitive. This generated reference does **not** invent range, rounding, aliasing, or failure guarantees absent from the header. A missing contract detail is a review item, not an implied guarantee.

Implemented public declarations in this tree: **37**. Candidate source packages assigned: **38**; candidate count is not API count.

An included declaration without a matching implementation in this project is not counted as an implemented public API. Such declarations are listed separately as dependencies or ownership gaps below.

## Declarations

### `pc_backoff_deterministic_jitter_u32`

- Header: `include/pc_backoff_deterministic_jitter_u32.h`
- Declaration: `bool pc_backoff_deterministic_jitter_u32(uint32_t retry_index, uint32_t base_delay, uint32_t maximum_delay, uint32_t seed, uint32_t *delay);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/4607_backoff-deterministic-jitter-u32_pc_backoff_deterministic_jitter_u32.c`
- Test inventory: No direct call was located by the current source inventory scan.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_backoff_fibonacci_u32`

- Header: `include/pc_backoff_fibonacci_u32.h`
- Declaration: `bool pc_backoff_fibonacci_u32(uint32_t retry_index, uint32_t initial_delay, uint32_t maximum_delay, uint32_t *delay);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/4605_backoff-fibonacci-u32_pc_backoff_fibonacci_u32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_backoff_retry_count_fit_u32`

- Header: `include/pc_backoff_retry_count_fit_u32.h`
- Declaration: `bool pc_backoff_retry_count_fit_u32(uint32_t base, uint32_t cap, uint32_t budget, uint32_t *attempt_count);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/4612_backoff-retry-count-fit-u32_pc_backoff_retry_count_fit_u32.c`
- Test inventory: No direct call was located by the current source inventory scan.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_backoff_total_delay_u32`

- Header: `include/pc_backoff_total_delay_u32.h`
- Declaration: `bool pc_backoff_total_delay_u32(uint32_t base, uint32_t attempt_count, uint32_t cap, uint32_t *total_delay);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/4609_backoff-total-delay-u32_pc_backoff_total_delay_u32.c`
- Test inventory: No direct call was located by the current source inventory scan.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_classify_hysteresis_u32`

- Header: `include/pc_classify_hysteresis_u32.h`
- Declaration: `bool pc_classify_hysteresis_u32(const uint32_t *scores, uint8_t count, uint8_t current_class, uint32_t min_switch_delta, uint8_t *next_class);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/4494_classify-hysteresis-u32_pc_classify_hysteresis_u32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_control_output_slew_i32`

- Header: `include/pc_control_output_slew_i32.h`
- Declaration: `int32_t pc_control_output_slew_i32(int32_t current, int32_t target, uint32_t max_step);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0376_control-output-slew-i32_pc_control_output_slew_i32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_counter_leaky_u32`

- Header: `include/pc_counter_leaky_u32.h`
- Declaration: `bool pc_counter_leaky_u32(uint32_t now, uint32_t capacity, uint32_t leak_interval, pc_counter_leaky_u32_state *state, bool *admitted);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0205_counter-leaky-u32_pc_counter_leaky_u32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_deadzone_soft_q_experiment`

- Header: `include/pc_deadzone_soft_q.h`
- Declaration: `bool pc_deadzone_soft_q_experiment(int32_t input_raw, int32_t deadzone_raw, int32_t *out_raw);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/1086_deadzone-soft-q_pc_deadzone_soft_q.c`
- Test inventory: A direct call occurs in a preserved module test source; registration is conditional on module source availability and the test not requiring optional __int128.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_debounce_majority_bool`

- Header: `include/pc_debounce_majority_bool.h`
- Declaration: `bool pc_debounce_majority_bool(pc_debounce_majority_state *state, uint8_t window, bool sample, bool *stable, bool *ready);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0182_debounce-majority-bool_pc_debounce_majority_bool.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_debounce_time_bool`

- Header: `include/pc_debounce_time_bool.h`
- Declaration: `bool pc_debounce_time_bool(pc_debounce_time_state *state, uint32_t now, uint32_t delay, bool sample, bool *stable);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0183_debounce-time-bool_pc_debounce_time_bool.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_event_rate_limit_u32`

- Header: `include/pc_event_rate_limit_u32.h`
- Declaration: `bool pc_event_rate_limit_u32(pc_event_rate_state *state, uint32_t now, uint32_t window_ticks, uint32_t max_events, bool *accepted);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0198_event-rate-limit-u32_pc_event_rate_limit_u32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_event_refractory_gate_u32`

- Header: `include/pc_event_refractory_gate_u32.h`
- Declaration: `bool pc_event_refractory_gate_u32(pc_event_refractory_state *state, uint32_t now, uint32_t refractory, bool event, bool *accepted);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0197_event-refractory-gate-u32_pc_event_refractory_gate_u32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_foldback_clip_i32_experiment`

- Header: `include/pc_foldback_clip_i32.h`
- Declaration: `bool pc_foldback_clip_i32_experiment(int32_t input,int32_t limit,int32_t *out);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/1085_foldback-clip-i32_pc_foldback_clip_i32.c`
- Test inventory: A direct call occurs in a preserved module test source; registration is conditional on module source availability and the test not requiring optional __int128.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_glitch_count_u32`

- Header: `include/pc_glitch_count_u32.h`
- Declaration: `bool pc_glitch_count_u32(bool is_glitch, uint32_t *count);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0189_glitch-count-u32_pc_glitch_count_u32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_hysteresis_symmetric_i32`

- Header: `include/pc_hysteresis_symmetric_i32.h`
- Declaration: `bool pc_hysteresis_symmetric_i32(int32_t x, int32_t center, uint32_t radius, bool *active);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0932_hysteresis-symmetric-i32_pc_hysteresis_symmetric_i32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_input_majority7_bool`

- Header: `include/pc_input_majority7_bool.h`
- Declaration: `bool pc_input_majority7_bool(bool a, bool b, bool c, bool d, bool e, bool f, bool g);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/2403_input-majority7-bool_pc_input_majority7_bool.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_output_min_on_enforce_bool`

- Header: `include/pc_output_min_on_enforce_bool.h`
- Declaration: `bool pc_output_min_on_enforce_bool(pc_output_min_on_state *state, bool request_on, uint32_t now, uint32_t min_on_ticks, bool *output);`
- Header description: Apply a requested output with enforced minimum-on dwell. First update starts from off. An on request energizes immediately; an off request is held while (now - on_since) modulo 2^32 is below min_on_ticks. min_on_ticks must be <= UINT32_MAX/2 and update gaps must remain below the uint32 half range. Keep min_on_ticks fixed while output is on. The elapsed interval to the first off request must be less than one full uint32 cycle. State and output storage must not overlap. On failure, state and *output are unchanged.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/2421_output-min-on-enforce-bool_pc_output_min_on_enforce_bool.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_pid_bumpless_transfer_q`

- Header: `include/pc_pid_bumpless_transfer_q.h`
- Declaration: `bool pc_pid_bumpless_transfer_q(int32_t output_q, int32_t proportional_q, int32_t derivative_q, int32_t *integral_q);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0388_pid-bumpless-transfer-q_pc_pid_bumpless_transfer_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_pid_derivative_on_measurement_q`

- Header: `include/pc_pid_derivative_on_measurement_q.h`
- Declaration: `bool pc_pid_derivative_on_measurement_q(int32_t measurement, int32_t previous_measurement, int32_t gain_q16, uint32_t elapsed_ticks, int32_t *derivative_q16);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0381_pid-derivative-on-measurement-q_pc_pid_derivative_on_measurement_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_pid_tune_ty_pi_q`

- Header: `include/pc_pid_tune_ty_pi_q.h`
- Declaration: `bool pc_pid_tune_ty_pi_q(int32_t ku_q16_16, int32_t pu_q16_16, int32_t *kp_q16_16, int32_t *ti_q16_16);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/2814_pid-tune-ty-pi-q_pc_pid_tune_ty_pi_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_pid_tune_ty_pid_q`

- Header: `include/pc_pid_tune_ty_pid_q.h`
- Declaration: `bool pc_pid_tune_ty_pid_q(int32_t ku_q16_16, int32_t pu_q16_16, int32_t *kp_q16_16, int32_t *ti_q16_16, int32_t *td_q16_16);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/2815_pid-tune-ty-pid-q_pc_pid_tune_ty_pid_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_pid_tune_zn_pi_q`

- Header: `include/pc_pid_tune_zn_pi_q.h`
- Declaration: `bool pc_pid_tune_zn_pi_q(int32_t ku_q16_16, int32_t pu_q16_16, int32_t *kp_q16_16, int32_t *ti_q16_16);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/2811_pid-tune-zn-pi-q_pc_pid_tune_zn_pi_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_pid_tune_zn_pid_q`

- Header: `include/pc_pid_tune_zn_pid_q.h`
- Declaration: `bool pc_pid_tune_zn_pid_q(int32_t ku_q16_16, int32_t pu_q16_16, int32_t *kp_q16_16, int32_t *ti_q16_16, int32_t *td_q16_16);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/2812_pid-tune-zn-pid-q_pc_pid_tune_zn_pid_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_quantize_deadzone_i32`

- Header: `include/pc_quantize_deadzone_i32.h`
- Declaration: `bool pc_quantize_deadzone_i32(int32_t value, int32_t deadzone, int32_t step, int32_t *quantized);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0070_quantize-deadzone-i32_pc_quantize_deadzone_i32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_queue_hysteresis_state_u32`

- Header: `include/pc_queue_hysteresis_state_u32.h`
- Declaration: `bool pc_queue_hysteresis_state_u32(uint32_t occupancy, uint32_t lower, uint32_t upper, bool *active);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/1755_queue-hysteresis-state-u32_pc_queue_hysteresis_state_u32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_retry_backoff_exponential_u32`

- Header: `include/pc_retry_backoff_exponential_u32.h`
- Declaration: `bool pc_retry_backoff_exponential_u32(uint32_t retry_index, uint32_t initial_delay, uint32_t maximum_delay, uint32_t *delay);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0757_retry-backoff-exponential-u32_pc_retry_backoff_exponential_u32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_retry_backoff_linear_u32`

- Header: `include/pc_retry_backoff_linear_u32.h`
- Declaration: `bool pc_retry_backoff_linear_u32(uint32_t retry_index, uint32_t initial_delay, uint32_t increment, uint32_t maximum_delay, uint32_t *delay);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0756_retry-backoff-linear-u32_pc_retry_backoff_linear_u32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_state_majority3_u32`

- Header: `include/pc_state_majority3_u32.h`
- Declaration: `bool pc_state_majority3_u32(uint32_t a,uint32_t b,uint32_t c,uint32_t *majority,bool *has_majority);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0668_state-majority3-u32_pc_state_majority3_u32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_state_majority5_u32`

- Header: `include/pc_state_majority5_u32.h`
- Declaration: `bool pc_state_majority5_u32(uint32_t a,uint32_t b,uint32_t c,uint32_t d,uint32_t e,uint32_t *majority,bool *has_majority);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0669_state-majority5-u32_pc_state_majority5_u32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_threshold_otsu_hint_u32`

- Header: `include/pc_threshold_otsu_hint_u32.h`
- Declaration: `bool pc_threshold_otsu_hint_u32(const uint32_t histogram[256], uint32_t *threshold_out);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/4465_threshold-otsu-hint-u32_pc_threshold_otsu_hint_u32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_threshold_release_time_u32`

- Header: `include/pc_threshold_release_time_u32.h`
- Declaration: `bool pc_threshold_release_time_u32(pc_threshold_release_state *state, uint32_t now, uint32_t delay, bool threshold);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0939_threshold-release-time-u32_pc_threshold_release_time_u32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_threshold_sensitivity_q`

- Header: `include/pc_threshold_sensitivity_q.h`
- Declaration: `bool pc_threshold_sensitivity_q(uint32_t true_positive, uint32_t false_negative, unsigned fractional_bits, int32_t *sensitivity_q);`
- Header description: Encode threshold sensitivity (true-positive rate) as round_nearest_even(true_positive * 2^fractional_bits (true_positive + false_negative)). fractional_bits is 0..30. False is returned for null output, zero actual positives, or an invalid scale; output is unchanged on failure.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/4478_threshold-sensitivity-q_pc_threshold_sensitivity_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_threshold_specificity_hint_q`

- Header: `include/pc_threshold_specificity_hint_q.h`
- Declaration: `bool pc_threshold_specificity_hint_q(uint32_t true_negative, uint32_t false_positive, unsigned fractional_bits, int32_t *specificity_q);`
- Header description: Encode empirical threshold specificity (true-negative rate) as round_nearest_even(true_negative * 2^fractional_bits (true_negative + false_positive)). fractional_bits is 0..30. False is returned for null output, zero actual negatives, or an invalid scale; output is unchanged on failure. The value is an empirical hint, not a population-confidence guarantee.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/4479_threshold-specificity-hint-q_pc_threshold_specificity_hint_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_threshold_triangle_hint_u32`

- Header: `include/pc_threshold_triangle_hint_u32.h`
- Declaration: `bool pc_threshold_triangle_hint_u32(const uint32_t histogram[256], uint32_t *threshold);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/4466_threshold-triangle-hint-u32_pc_threshold_triangle_hint_u32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_timeout_backoff_cap_u32`

- Header: `include/roundmath/timeout_backoff_cap_u32.h`
- Declaration: `bool pc_timeout_backoff_cap_u32(uint32_t base, uint32_t attempt, uint32_t cap, uint32_t *delay);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/4607_backoff-deterministic-jitter-u32_pc_backoff_deterministic_jitter_u32.c`
- Test inventory: No direct call was located by the current source inventory scan.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_watchdog_task_all_alive_u32`

- Header: `include/pc_watchdog_task_all_alive_u32.h`
- Declaration: `bool pc_watchdog_task_all_alive_u32(uint32_t required_mask, uint32_t alive_mask);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/2470_watchdog-task-all-alive-u32_pc_watchdog_task_all_alive_u32.c`
- Test inventory: No direct call was located by the current source inventory scan.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_weighted_choice_threshold_u32`

- Header: `include/pc_weighted_choice_threshold_u32.h`
- Declaration: `bool pc_weighted_choice_threshold_u32(const uint32_t *weights,size_t count,uint32_t threshold,uint32_t *index);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0656_weighted-choice-threshold-u32_pc_weighted_choice_threshold_u32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

## Declarations not implemented in this project

These headers are retained as dependency or provenance artifacts. They are not counted as this project's callable API until a corresponding implementation is included and linked.

- `pc_control_output_clamp_i32` — `include/roundmath/control_output_clamp_i32.h`; no definition found under this project's `src/`.

- `pc_splitmix32_step` — `include/roundmath/splitmix32_step.h`; no definition found under this project's `src/`.
