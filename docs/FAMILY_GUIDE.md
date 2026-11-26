# Regulenta functional guide

Regulenta provides 36 public C99 operations for bounded control logic, event qualification and feedback helpers.

## Event and state qualification

- Debounce and voting: `debounce_majority_bool`, `debounce_time_bool`, `input_majority7_bool`, `state_majority3_u32`, `state_majority5_u32`.
- Event timing: `event_rate_limit_u32`, `event_refractory_gate_u32`, `threshold_release_time_u32`, `output_min_on_enforce_bool`.
- State persistence: `counter_leaky_u32`, `glitch_count_u32`, `watchdog_task_all_alive_u32`.

## Limits and selection

- Hysteresis: `classify_hysteresis_u32`, `hysteresis_symmetric_i32`, `queue_hysteresis_state_u32`.
- Threshold hints: `threshold_otsu_hint_u32`, `threshold_triangle_hint_u32`, `threshold_sensitivity_q`, `threshold_specificity_hint_q`.
- Weighted selection: `weighted_choice_threshold_u32`.

## Control and fixed-point helpers

- Output shaping: `control_output_slew_i32`, `foldback_clip_i32`, `deadzone_soft_q`, `quantize_deadzone_i32`.
- PID operations: bumpless transfer, derivative-on-measurement, and Tyreus-Luyben and Ziegler-Nichols PI/PID tuning functions.

## Retry policy

- Linear, exponential, Fibonacci, capped binary, deterministic jitter, total-delay and retry-count-fit operations.

These categories describe purpose, not interchangeable semantics. Use the per-function contract in [API reference](API_REFERENCE.md), especially state initialization, timer wrap assumptions, output-on-failure rules and rounding behavior. Every public operation has an enabled direct test in the default test configuration described in [Testing](TESTING.md).
