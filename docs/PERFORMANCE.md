# Performance measurements

## ESP32-S3 validation build (2026-12-08)

- Target: ESP32-S3 at 240 MHz.
- Toolchain: ESP-IDF 5.5.1, Xtensa GCC 14.2.0.
- Optimization: `-O3`; checks retained in test code.
- Hardware test programs: 43/43 passed.
- Validation application image: 253,024 bytes. This includes ESP-IDF runtime and the test harness; it is not the isolated library footprint.
- Per-operation cycle counts: NOT MEASURED.
- Isolated library flash, static RAM, and stack usage: NOT MEASURED.
- Main task stack configured at 24,576 bytes; this is not a measured usage or a proven bound.

No isolated performance or memory guarantee is inferred from this validation build.

## ESP32-S3 API profiling - 2026-12-09

Measured on the ESP32-S3 revision v0.2 at 240 MHz using ESP-IDF 5.5.1 and Xtensa GCC 14.2.0 (`-O3`). Profiling is opt-in in the hardware project (`-D HW_PROFILE_MODE=ON`); the normal hardware test build does not compile profiler hooks or skip test cases. The profile build applied `-finstrument-functions` to library translation units. Values are observed cycles per call (mean, minimum and maximum) for calls reached by those tests. The instrumentation excludes each function's own entry/exit hook work from its local interval, but nested library calls are included and their profiler hook work can affect the caller interval. Maximum values are observations, not worst-case execution-time bounds. A call count of zero means the profile test set did not reach that API.

The uninstrumented validation link map attributes **6679 bytes of linked flash sections** and **0 bytes of linked static RAM sections** to `36` production source objects. These are source-object contributions from the test-linked build, not a universal full-library package size. Runtime, test harness and profiler sections are excluded. Stack usage was not measured.

| Public API | Calls | Mean cycles | Minimum | Maximum |
|---|---:|---:|---:|---:|
| `regulenta_backoff_deterministic_jitter_u32` | 100002 | 447 | 49 | 2125 |
| `regulenta_backoff_fibonacci_u32` | 100246 | 84 | 37 | 1618 |
| `regulenta_backoff_retry_count_fit_u32` | 100004 | 1073 | 39 | 3752 |
| `regulenta_backoff_total_delay_u32` | 100005 | 488 | 40 | 3518 |
| `regulenta_classify_hysteresis_u32` | 1106252 | 135 | 45 | 1579 |
| `regulenta_control_output_slew_i32` | 1000206 | 51 | 48 | 1490 |
| `regulenta_counter_leaky_u32` | 15 | 162 | 47 | 1157 |
| `regulenta_deadzone_soft_q` | 100037 | 46 | 35 | 1456 |
| `regulenta_debounce_majority_bool` | 5726 | 84 | 52 | 1507 |
| `regulenta_debounce_time_bool` | 100016 | 59 | 44 | 1476 |
| `regulenta_event_rate_limit_u32` | 100015 | 72 | 53 | 1490 |
| `regulenta_event_refractory_gate_u32` | 9 | 177 | 44 | 1106 |
| `regulenta_foldback_clip_i32` | 100078 | 129 | 38 | 1520 |
| `regulenta_glitch_count_u32` | 5 | 100 | 36 | 326 |
| `regulenta_hysteresis_symmetric_i32` | 105260 | 56 | 39 | 1470 |
| `regulenta_input_majority7_bool` | 128 | 34 | 33 | 182 |
| `regulenta_output_min_on_enforce_bool` | 12 | 171 | 44 | 1361 |
| `regulenta_pid_bumpless_transfer_q` | 4 | 178 | 36 | 575 |
| `regulenta_pid_derivative_on_measurement_q` | 1000009 | 278 | 45 | 1795 |
| `regulenta_pid_tune_ty_pi_q` | 100090 | 476 | 43 | 2724 |
| `regulenta_pid_tune_ty_pid_q` | 100094 | 735 | 44 | 5459 |
| `regulenta_pid_tune_zn_pi_q` | 100091 | 519 | 44 | 3698 |
| `regulenta_pid_tune_zn_pid_q` | 100093 | 669 | 41 | 4119 |
| `regulenta_quantize_deadzone_i32` | 11 | 376 | 47 | 1369 |
| `regulenta_queue_hysteresis_state_u32` | 100008 | 51 | 35 | 1460 |
| `regulenta_retry_backoff_exponential_u32` | 200240 | 54 | 36 | 1462 |
| `regulenta_retry_backoff_linear_u32` | 100006 | 44 | 36 | 1460 |
| `regulenta_state_majority3_u32` | 515 | 50 | 39 | 663 |
| `regulenta_state_majority5_u32` | 1028 | 92 | 47 | 1163 |
| `regulenta_threshold_otsu_hint_u32` | 9 | 425507 | 44 | 1521104 |
| `regulenta_threshold_release_time_u32` | 100011 | 64 | 46 | 1116 |
| `regulenta_threshold_sensitivity_q` | 6 | 396 | 44 | 1720 |
| `regulenta_threshold_specificity_hint_q` | 6 | 349 | 43 | 1435 |
| `regulenta_threshold_triangle_hint_u32` | 10 | 3766 | 46 | 10044 |
| `regulenta_watchdog_task_all_alive_u32` | 100001 | 39 | 39 | 1446 |
| `regulenta_weighted_choice_threshold_u32` | 13 | 158 | 43 | 1061 |
