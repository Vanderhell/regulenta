# Regulenta API reference

This reference inventories the 36 callable public functions declared under `include/regulenta/`. Public functions, types, constants and include paths use the `regulenta_` namespace. Each public header is self-contained and may be included from C or C++.

The header contract text and function declaration below are authoritative. Where a header does not state rounding, aliasing, or error-output behavior, no additional guarantee is implied by this reference.

## `regulenta_backoff_deterministic_jitter_u32`

- Header: `include/regulenta/backoff_deterministic_jitter_u32.h`
- Implementation: `src/backoff_deterministic_jitter_u32.c`
- Declaration: `bool regulenta_backoff_deterministic_jitter_u32(uint32_t retry_index, uint32_t base_delay, uint32_t maximum_delay, uint32_t seed, uint32_t *delay);`
- Contract: Deterministic full-jitter retry delay. The capped binary bound is min(base_delay * 2^retry_index, maximum_delay). A counter-derived SplitMix32 word seeded by (seed,retry_index) maps the delay into [0,bound) by multiply-high. Equal arguments yield equal delays. Zero base/cap are valid; null delay returns false without writing.
- Direct test(s): `tests/direct_backoff_coverage.c`

## `regulenta_backoff_fibonacci_u32`

- Header: `include/regulenta/backoff_fibonacci_u32.h`
- Implementation: `src/backoff_fibonacci_u32.c`
- Declaration: `bool regulenta_backoff_fibonacci_u32(uint32_t retry_index, uint32_t initial_delay, uint32_t maximum_delay, uint32_t *delay);`
- Contract: Return a capped Fibonacci retry delay. retry_index is zero-based and the sequence is initial, initial, 2*initial, 3*initial, ... . initial_delay must not exceed maximum_delay. On invalid input, return false without modifying delay. Zero initial/max are valid.
- Direct test(s): `tests/backoff_fibonacci_u32_test_backoff.c`, `tests/backoff_saturation_differential.c` (100,000 fixed-seed cases; exact uint64 recurrence oracle and UINT32_MAX retry boundary).

## `regulenta_backoff_retry_count_fit_u32`

- Header: `include/regulenta/backoff_retry_count_fit_u32.h`
- Implementation: `src/backoff_retry_count_fit_u32.c`
- Declaration: `bool regulenta_backoff_retry_count_fit_u32(uint32_t base, uint32_t cap, uint32_t budget, uint32_t *attempt_count);`
- Contract: Maximum number of zero-based capped-binary-backoff intervals fitting budget. Zero budget is valid and returns zero. For positive budget, base and cap must be nonzero. Null output/invalid input returns false without writing.
- Direct test(s): `tests/direct_backoff_coverage.c`

## `regulenta_backoff_total_delay_u32`

- Header: `include/regulenta/backoff_total_delay_u32.h`
- Implementation: `src/backoff_total_delay_u32.c`
- Declaration: `bool regulenta_backoff_total_delay_u32(uint32_t base, uint32_t attempt_count, uint32_t cap, uint32_t *total_delay);`
- Contract: Sum the first attempt_count zero-based capped binary-backoff intervals. A zero count is valid and returns zero even when base/cap are zero. For a nonzero count, base and cap must be nonzero. On uint32 overflow or invalid input, return false without modifying total_delay.
- Direct test(s): `tests/direct_backoff_coverage.c`

## `regulenta_classify_hysteresis_u32`

- Header: `include/regulenta/classify_hysteresis_u32.h`
- Implementation: `src/classify_hysteresis_u32.c`
- Declaration: `bool regulenta_classify_hysteresis_u32(const uint32_t *scores, uint8_t count, uint8_t current_class, uint32_t min_switch_delta, uint8_t *next_class);`
- Contract: Keep current_class unless another score exceeds it by at least min_switch_delta. Ties retain current; equal challenger scores choose lowest input index. Counts are 2..8. Invalid input preserves next_class.
- Direct test(s): `tests/classify_hysteresis_u32_hysteresis_cli.c`, `tests/classify_hysteresis_u32_longrun.c`, `tests/classify_hysteresis_u32_test_api_contract.c`, `tests/classify_hysteresis_differential.c` (exhaustive small score arrays and 100,000 fixed-seed full-width cases against a two-pass maximum/tie oracle).

## `regulenta_control_output_slew_i32`

- Header: `include/regulenta/control_output_slew_i32.h`
- Implementation: `src/control_output_slew_i32.c`
- Declaration: `int32_t regulenta_control_output_slew_i32(int32_t current, int32_t target, uint32_t max_step);`
- Contract: Move signed current toward target by at most max_step; never overshoot.
- Direct test(s): `tests/control_output_slew_i32_test_slew.c`

## `regulenta_counter_leaky_u32`

- Header: `include/regulenta/counter_leaky_u32.h`
- Implementation: `src/counter_leaky_u32.c`
- Declaration: `bool regulenta_counter_leaky_u32(uint32_t now, uint32_t capacity, uint32_t leak_interval, regulenta_counter_leaky_u32_state *state, bool *admitted);`
- Contract: Record one unit at now. Returns false only for invalid arguments/state/configuration.
- Direct test(s): `tests/counter_leaky_u32_test.c`

## `regulenta_deadzone_soft_q`

- Header: `include/regulenta/deadzone_soft_q.h`
- Implementation: `src/deadzone_soft_q.c`
- Declaration: `bool regulenta_deadzone_soft_q(int32_t input_raw, int32_t deadzone_raw, int32_t *out_raw);`
- Contract: Subtract a symmetric deadzone from input_raw, returning zero inside it. deadzone_raw must be nonnegative; null output or a negative deadzone fails without writing. Inputs and output use the same raw fixed-point scale.
- Direct test(s): `tests/deadzone_soft_q_test.c`

## `regulenta_debounce_majority_bool`

- Header: `include/regulenta/debounce_majority_bool.h`
- Implementation: `src/debounce_majority_bool.c`
- Declaration: `bool regulenta_debounce_majority_bool(regulenta_debounce_majority_state *state, uint8_t window, bool sample, bool *stable, bool *ready);`
- Contract: Sliding odd-width majority window, 1..31 samples; stable is held until full.
- Direct test(s): `tests/debounce_majority_bool_test_exhaustive.c`

## `regulenta_debounce_time_bool`

- Header: `include/regulenta/debounce_time_bool.h`
- Implementation: `src/debounce_time_bool.c`
- Declaration: `bool regulenta_debounce_time_bool(regulenta_debounce_time_state *state, uint32_t now, uint32_t delay, bool sample, bool *stable);`
- Contract: Initialize state with {0u, 0u, false}. delay must be in [1, 2^31-1].
- Direct test(s): `tests/debounce_time_bool_test.c`, `tests/time_state_differential.c` (100,000 fixed-seed state transitions against an absolute-time model; timer-wrap threshold cases).

## `regulenta_event_rate_limit_u32`

- Header: `include/regulenta/event_rate_limit_u32.h`
- Implementation: `src/event_rate_limit_u32.c`
- Declaration: `bool regulenta_event_rate_limit_u32(regulenta_event_rate_state *state, uint32_t now, uint32_t window_ticks, uint32_t max_events, bool *accepted);`
- Contract: Admit at most max_events in each fixed window anchored by its first accepted event.
- Direct test(s): `tests/event_rate_limit_u32_test.c`, `tests/time_state_differential.c` (100,000 fixed-seed state transitions against an absolute-time model; fixed-window wrap cases).

## `regulenta_event_refractory_gate_u32`

- Header: `include/regulenta/event_refractory_gate_u32.h`
- Implementation: `src/event_refractory_gate_u32.c`
- Declaration: `bool regulenta_event_refractory_gate_u32(regulenta_event_refractory_state *state, uint32_t now, uint32_t refractory, bool event, bool *accepted);`
- Contract: Gate event notifications; first event passes, later events need refractory ticks.
- Direct test(s): `tests/event_refractory_gate_u32_test.c`

## `regulenta_foldback_clip_i32`

- Header: `include/regulenta/foldback_clip_i32.h`
- Implementation: `src/foldback_clip_i32.c`
- Declaration: `bool regulenta_foldback_clip_i32(int32_t input,int32_t limit,int32_t *out);`
- Contract: Triangle-wave foldback, period 4*limit; requires limit>0.
- Direct test(s): `tests/foldback_clip_i32_test.c`

## `regulenta_glitch_count_u32`

- Header: `include/regulenta/glitch_count_u32.h`
- Implementation: `src/glitch_count_u32.c`
- Declaration: `bool regulenta_glitch_count_u32(bool is_glitch, uint32_t *count);`
- Contract: Add one classified glitch, saturating at UINT32_MAX.
- Direct test(s): `tests/glitch_count_u32_test.c`

## `regulenta_hysteresis_symmetric_i32`

- Header: `include/regulenta/hysteresis_symmetric_i32.h`
- Implementation: `src/hysteresis_symmetric_i32.c`
- Declaration: `bool regulenta_hysteresis_symmetric_i32(int32_t x, int32_t center, uint32_t radius, bool *active);`
- Contract: Stateful symmetric hysteresis. radius must be nonzero. An inactive state activates at x >= center + radius; an active state releases at x <= center - radius. Invalid input leaves *active unchanged.
- Direct test(s): `tests/hysteresis_symmetric_i32_test_hysteresis_symmetric.c`

## `regulenta_input_majority7_bool`

- Header: `include/regulenta/input_majority7_bool.h`
- Implementation: `src/input_majority7_bool.c`
- Declaration: `bool regulenta_input_majority7_bool(bool a, bool b, bool c, bool d, bool e, bool f, bool g);`
- Contract: Return true iff at least four of seven simultaneous inputs are true.
- Direct test(s): `tests/input_majority7_bool_test.c`

## `regulenta_output_min_on_enforce_bool`

- Header: `include/regulenta/output_min_on_enforce_bool.h`
- Implementation: `src/output_min_on_enforce_bool.c`
- Declaration: `bool regulenta_output_min_on_enforce_bool(regulenta_output_min_on_state *state, bool request_on, uint32_t now, uint32_t min_on_ticks, bool *output);`
- Contract: Apply a requested output with enforced minimum-on dwell. First update starts from off. An on request energizes immediately; an off request is held while (now - on_since) modulo 2^32 is below min_on_ticks. min_on_ticks must be <= UINT32_MAX/2 and update gaps must remain below the uint32 half range. Keep min_on_ticks fixed while output is on. The elapsed interval to the first off request must be less than one full uint32 cycle. State and output storage must not overlap. On failure, state and *output are unchanged.
- Direct test(s): `tests/output_min_on_enforce_bool_test.c`

## `regulenta_pid_bumpless_transfer_q`

- Header: `include/regulenta/pid_bumpless_transfer_q.h`
- Implementation: `src/pid_bumpless_transfer_q.c`
- Declaration: `bool regulenta_pid_bumpless_transfer_q(int32_t output_q, int32_t proportional_q, int32_t derivative_q, int32_t *integral_q);`
- Contract: Set integral_q so proportional_q + integral_q + derivative_q equals output_q exactly. All values use the same Q scale. Overflow/null fails atomically.
- Direct test(s): `tests/pid_bumpless_transfer_q_test_transfer.c`

## `regulenta_pid_derivative_on_measurement_q`

- Header: `include/regulenta/pid_derivative_on_measurement_q.h`
- Implementation: `src/pid_derivative_on_measurement_q.c`
- Declaration: `bool regulenta_pid_derivative_on_measurement_q(int32_t measurement, int32_t previous_measurement, int32_t gain_q16, uint32_t elapsed_ticks, int32_t *derivative_q16);`
- Contract: Return nearest-even Q16 of -(measurement-previous)*gain_q16/elapsed_ticks. gain_q16 is Q16 output-units per measurement-unit per timer tick. Zero elapsed time, null output, or int32 result overflow fails atomically.
- Direct test(s): `tests/pid_derivative_on_measurement_q_test_derivative.c`

## `regulenta_pid_tune_ty_pi_q`

- Header: `include/regulenta/pid_tune_ty_pi_q.h`
- Implementation: `src/pid_tune_ty_pi_q.c`
- Declaration: `bool regulenta_pid_tune_ty_pi_q(int32_t ku_q16_16, int32_t pu_q16_16, int32_t *kp_q16_16, int32_t *ti_q16_16);`
- Contract: Q16.16 standard-form Tyreus-Luyben PI: Kp=Ku/3.2, Ti=2.2 Pu.
- Direct test(s): `tests/pid_tune_ty_pi_q_test_ty_pi.c`, `tests/pid_tuning_differential.c` (100,000 fixed-seed inputs, exact binary-search nearest-even oracle and atomic failure checks).

## `regulenta_pid_tune_ty_pid_q`

- Header: `include/regulenta/pid_tune_ty_pid_q.h`
- Implementation: `src/pid_tune_ty_pid_q.c`
- Declaration: `bool regulenta_pid_tune_ty_pid_q(int32_t ku_q16_16, int32_t pu_q16_16, int32_t *kp_q16_16, int32_t *ti_q16_16, int32_t *td_q16_16);`
- Contract: Q16.16 standard-form Tyreus-Luyben PID: Kp=5/11 Ku, Ti=11/5 Pu, Td=10/63 Pu.
- Direct test(s): `tests/pid_tune_ty_pid_q_test_ty_pid.c`, `tests/pid_tuning_differential.c` (100,000 fixed-seed inputs, exact binary-search nearest-even oracle and atomic failure checks).

## `regulenta_pid_tune_zn_pi_q`

- Header: `include/regulenta/pid_tune_zn_pi_q.h`
- Implementation: `src/pid_tune_zn_pi_q.c`
- Declaration: `bool regulenta_pid_tune_zn_pi_q(int32_t ku_q16_16, int32_t pu_q16_16, int32_t *kp_q16_16, int32_t *ti_q16_16);`
- Contract: Q16.16 standard-form PI: Kp=9/20 Ku, Ti=5/6 Pu; nearest-even.
- Direct test(s): `tests/pid_tune_zn_pi_q_test_zn_pi.c`, `tests/pid_tuning_differential.c` (100,000 fixed-seed inputs, exact binary-search nearest-even oracle and atomic failure checks).

## `regulenta_pid_tune_zn_pid_q`

- Header: `include/regulenta/pid_tune_zn_pid_q.h`
- Implementation: `src/pid_tune_zn_pid_q.c`
- Declaration: `bool regulenta_pid_tune_zn_pid_q(int32_t ku_q16_16, int32_t pu_q16_16, int32_t *kp_q16_16, int32_t *ti_q16_16, int32_t *td_q16_16);`
- Contract: Q16.16 standard-form PID: Kp=3/5 Ku, Ti=Pu/2, Td=Pu/8.
- Direct test(s): `tests/pid_tune_zn_pid_q_test_zn_pid.c`, `tests/pid_tuning_differential.c` (100,000 fixed-seed inputs, exact binary-search nearest-even oracle and atomic failure checks).

## `regulenta_quantize_deadzone_i32`

- Header: `include/regulenta/quantize_deadzone_i32.h`
- Implementation: `src/quantize_deadzone_i32.c`
- Declaration: `bool regulenta_quantize_deadzone_i32(int32_t value, int32_t deadzone, int32_t step, int32_t *quantized);`
- Contract: Zero inside deadzone; quantize distance beyond its edge to nearest-even steps.
- Direct test(s): `tests/quantize_deadzone_i32_test_basic.c`

## `regulenta_queue_hysteresis_state_u32`

- Header: `include/regulenta/queue_hysteresis_state_u32.h`
- Implementation: `src/queue_hysteresis_state_u32.c`
- Declaration: `bool regulenta_queue_hysteresis_state_u32(uint32_t occupancy, uint32_t lower, uint32_t upper, bool *active);`
- Contract: Set active at occupancy >= upper and clear it at occupancy <= lower. Require lower < upper; invalid arguments leave *active unchanged.
- Direct test(s): `tests/queue_hysteresis_state_u32_test_c.c`

## `regulenta_retry_backoff_exponential_u32`

- Header: `include/regulenta/retry_backoff_exponential_u32.h`
- Implementation: `src/retry_backoff_exponential_u32.c`
- Declaration: `bool regulenta_retry_backoff_exponential_u32(uint32_t retry_index, uint32_t initial_delay, uint32_t maximum_delay, uint32_t *delay);`
- Contract: Return min(initial_delay * 2^retry_index, maximum_delay). The retry index is zero-based; zero initial delay and zero maximum are valid when ordered. If output is null or initial_delay > maximum_delay, return false unchanged.
- Direct test(s): `tests/retry_backoff_exponential_u32_test_basic.c`, `tests/backoff_saturation_differential.c` (100,000 fixed-seed cases; uint64 product reference, saturation and retry-index boundaries).

## `regulenta_retry_backoff_linear_u32`

- Header: `include/regulenta/retry_backoff_linear_u32.h`
- Implementation: `src/retry_backoff_linear_u32.c`
- Declaration: `bool regulenta_retry_backoff_linear_u32(uint32_t retry_index, uint32_t initial_delay, uint32_t increment, uint32_t maximum_delay, uint32_t *delay);`
- Contract: Return min(initial_delay + retry_index * increment, maximum_delay). retry_index is zero-based. Null output or initial_delay > maximum_delay returns false without writing.
- Direct test(s): `tests/retry_backoff_linear_u32_test_basic.c`

## `regulenta_state_majority3_u32`

- Header: `include/regulenta/state_majority3_u32.h`
- Implementation: `src/state_majority3_u32.c`
- Declaration: `bool regulenta_state_majority3_u32(uint32_t a,uint32_t b,uint32_t c,uint32_t *majority,bool *has_majority);`
- Contract: Categorical consensus: report a value occurring at least twice.
- Direct test(s): `tests/state_majority3_u32_test.c`

## `regulenta_state_majority5_u32`

- Header: `include/regulenta/state_majority5_u32.h`
- Implementation: `src/state_majority5_u32.c`
- Declaration: `bool regulenta_state_majority5_u32(uint32_t a,uint32_t b,uint32_t c,uint32_t d,uint32_t e,uint32_t *majority,bool *has_majority);`
- Contract: Report a categorical value occurring at least 3 times among five states.
- Direct test(s): `tests/state_majority5_u32_test.c`

## `regulenta_threshold_otsu_hint_u32`

- Header: `include/regulenta/threshold_otsu_hint_u32.h`
- Implementation: `src/threshold_otsu_hint_u32.c`
- Declaration: `bool regulenta_threshold_otsu_hint_u32(const uint32_t histogram[256], uint32_t *threshold_out);`
- Contract: For a fixed 256-bin uint32 histogram, return the smallest cut t (0..254) maximizing exact Otsu between-class variance. Samples > t belong to the upper class. Return false for null pointers, an empty or single-class histogram, or output aliasing a histogram bin. On failure, leave *threshold_out unchanged.
- Direct test(s): `tests/threshold_otsu_hint_u32_otsu_cli.c`, `tests/threshold_otsu_hint_u32_test_otsu_c.c`

## `regulenta_threshold_release_time_u32`

- Header: `include/regulenta/threshold_release_time_u32.h`
- Implementation: `src/threshold_release_time_u32.c`
- Declaration: `bool regulenta_threshold_release_time_u32(regulenta_threshold_release_state *state, uint32_t now, uint32_t delay, bool threshold);`
- Contract: Require a continuously false threshold for delay ticks before releasing an active state. A true threshold activates immediately and cancels pending release. delay must be in [1, UINT32_MAX/2]; use modulo-2^32 elapsed time. A gap longer than half-range restarts the pending interval. Invalid state or arguments leave the state unchanged.
- Direct test(s): `tests/threshold_release_time_u32_test_release_time.c`

## `regulenta_threshold_sensitivity_q`

- Header: `include/regulenta/threshold_sensitivity_q.h`
- Implementation: `src/threshold_sensitivity_q.c`
- Declaration: `bool regulenta_threshold_sensitivity_q(uint32_t true_positive, uint32_t false_negative, unsigned fractional_bits, int32_t *sensitivity_q);`
- Contract: Encode threshold sensitivity (true-positive rate) as round_nearest_even(true_positive * 2^fractional_bits / (true_positive + false_negative)). fractional_bits is 0..30. False is returned for null output, zero actual positives, or an invalid scale; output is unchanged on failure.
- Direct test(s): `tests/threshold_sensitivity_q_sensitivity_cli.c`, `tests/threshold_sensitivity_q_test_api_contract.c`

## `regulenta_threshold_specificity_hint_q`

- Header: `include/regulenta/threshold_specificity_hint_q.h`
- Implementation: `src/threshold_specificity_hint_q.c`
- Declaration: `bool regulenta_threshold_specificity_hint_q(uint32_t true_negative, uint32_t false_positive, unsigned fractional_bits, int32_t *specificity_q);`
- Contract: Encode empirical threshold specificity (true-negative rate) as round_nearest_even(true_negative * 2^fractional_bits / (true_negative + false_positive)). fractional_bits is 0..30. False is returned for null output, zero actual negatives, or an invalid scale; output is unchanged on failure. The value is an empirical hint, not a population-confidence guarantee.
- Direct test(s): `tests/threshold_specificity_hint_q_specificity_cli.c`, `tests/threshold_specificity_hint_q_test_api_contract.c`

## `regulenta_threshold_triangle_hint_u32`

- Header: `include/regulenta/threshold_triangle_hint_u32.h`
- Implementation: `src/threshold_triangle_hint_u32.c`
- Declaration: `bool regulenta_threshold_triangle_hint_u32(const uint32_t histogram[256], uint32_t *threshold);`
- Contract: Return the Triangle histogram threshold bin. Bins strictly above it are foreground. Empty histograms fail without modifying *threshold.
- Direct test(s): `tests/threshold_triangle_hint_u32_test_triangle_c.c`, `tests/threshold_triangle_hint_u32_triangle_cli.c`

## `regulenta_watchdog_task_all_alive_u32`

- Header: `include/regulenta/watchdog_task_all_alive_u32.h`
- Implementation: `src/watchdog_task_all_alive_u32.c`
- Declaration: `bool regulenta_watchdog_task_all_alive_u32(uint32_t required_mask, uint32_t alive_mask);`
- Contract: Fail closed for an empty required mask; ignore alive bits outside required.
- Direct test(s): `tests/direct_backoff_coverage.c`

## `regulenta_weighted_choice_threshold_u32`

- Header: `include/regulenta/weighted_choice_threshold_u32.h`
- Implementation: `src/weighted_choice_threshold_u32.c`
- Declaration: `bool regulenta_weighted_choice_threshold_u32(const uint32_t *weights,size_t count,uint32_t threshold,uint32_t *index);`
- Contract: Select first positive-weight bucket containing threshold in [0,total), n=1..32.
- Direct test(s): `tests/weighted_choice_threshold_u32_test.c`
