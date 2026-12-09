set(ROOT "${CMAKE_CURRENT_LIST_DIR}/../../..")
set(HW_TEST_SOURCES
"${ROOT}/tests/backoff_fibonacci_u32_test_backoff.c"
"${ROOT}/tests/backoff_saturation_differential.c"
"${ROOT}/tests/classify_hysteresis_differential.c"
"${ROOT}/tests/classify_hysteresis_u32_hysteresis_cli.c"
"${ROOT}/tests/classify_hysteresis_u32_longrun.c"
"${ROOT}/tests/classify_hysteresis_u32_test_api_contract.c"
"${ROOT}/tests/control_output_slew_i32_test_slew.c"
"${ROOT}/tests/counter_leaky_u32_test.c"
"${ROOT}/tests/deadzone_soft_q_test.c"
"${ROOT}/tests/debounce_majority_bool_test_exhaustive.c"
"${ROOT}/tests/debounce_time_bool_test.c"
"${ROOT}/tests/direct_backoff_coverage.c"
"${ROOT}/tests/event_rate_limit_u32_test.c"
"${ROOT}/tests/event_refractory_gate_u32_test.c"
"${ROOT}/tests/foldback_clip_i32_test.c"
"${ROOT}/tests/glitch_count_u32_test.c"
"${ROOT}/tests/hysteresis_symmetric_i32_test_hysteresis_symmetric.c"
"${ROOT}/tests/input_majority7_bool_test.c"
"${ROOT}/tests/output_min_on_enforce_bool_test.c"
"${ROOT}/tests/pid_bumpless_transfer_q_test_transfer.c"
"${ROOT}/tests/pid_derivative_on_measurement_q_test_derivative.c"
"${ROOT}/tests/pid_tune_ty_pid_q_test_ty_pid.c"
"${ROOT}/tests/pid_tune_ty_pi_q_test_ty_pi.c"
"${ROOT}/tests/pid_tune_zn_pid_q_test_zn_pid.c"
"${ROOT}/tests/pid_tune_zn_pi_q_test_zn_pi.c"
"${ROOT}/tests/pid_tuning_differential.c"
"${ROOT}/tests/quantize_deadzone_i32_test_basic.c"
"${ROOT}/tests/queue_hysteresis_state_u32_test_c.c"
"${ROOT}/tests/retry_backoff_exponential_u32_test_basic.c"
"${ROOT}/tests/retry_backoff_linear_u32_test_basic.c"
"${ROOT}/tests/state_majority3_u32_test.c"
"${ROOT}/tests/state_majority5_u32_test.c"
"${ROOT}/tests/threshold_otsu_hint_u32_otsu_cli.c"
"${ROOT}/tests/threshold_otsu_hint_u32_test_otsu_c.c"
"${ROOT}/tests/threshold_release_time_u32_test_release_time.c"
"${ROOT}/tests/threshold_sensitivity_q_sensitivity_cli.c"
"${ROOT}/tests/threshold_sensitivity_q_test_api_contract.c"
"${ROOT}/tests/threshold_specificity_hint_q_specificity_cli.c"
"${ROOT}/tests/threshold_specificity_hint_q_test_api_contract.c"
"${ROOT}/tests/threshold_triangle_hint_u32_test_triangle_c.c"
"${ROOT}/tests/threshold_triangle_hint_u32_triangle_cli.c"
"${ROOT}/tests/time_state_differential.c"
"${ROOT}/tests/weighted_choice_threshold_u32_test.c"
)
set(HW_LIBRARY_SOURCES
"${ROOT}/src/backoff_deterministic_jitter_u32.c"
"${ROOT}/src/backoff_fibonacci_u32.c"
"${ROOT}/src/backoff_retry_count_fit_u32.c"
"${ROOT}/src/backoff_total_delay_u32.c"
"${ROOT}/src/classify_hysteresis_u32.c"
"${ROOT}/src/control_output_slew_i32.c"
"${ROOT}/src/counter_leaky_u32.c"
"${ROOT}/src/deadzone_soft_q.c"
"${ROOT}/src/debounce_majority_bool.c"
"${ROOT}/src/debounce_time_bool.c"
"${ROOT}/src/event_rate_limit_u32.c"
"${ROOT}/src/event_refractory_gate_u32.c"
"${ROOT}/src/foldback_clip_i32.c"
"${ROOT}/src/glitch_count_u32.c"
"${ROOT}/src/hysteresis_symmetric_i32.c"
"${ROOT}/src/input_majority7_bool.c"
"${ROOT}/src/output_min_on_enforce_bool.c"
"${ROOT}/src/pid_bumpless_transfer_q.c"
"${ROOT}/src/pid_derivative_on_measurement_q.c"
"${ROOT}/src/pid_tune_ty_pi_q.c"
"${ROOT}/src/pid_tune_ty_pid_q.c"
"${ROOT}/src/pid_tune_zn_pi_q.c"
"${ROOT}/src/pid_tune_zn_pid_q.c"
"${ROOT}/src/quantize_deadzone_i32.c"
"${ROOT}/src/queue_hysteresis_state_u32.c"
"${ROOT}/src/retry_backoff_exponential_u32.c"
"${ROOT}/src/retry_backoff_linear_u32.c"
"${ROOT}/src/state_majority3_u32.c"
"${ROOT}/src/state_majority5_u32.c"
"${ROOT}/src/threshold_otsu_hint_u32.c"
"${ROOT}/src/threshold_release_time_u32.c"
"${ROOT}/src/threshold_sensitivity_q.c"
"${ROOT}/src/threshold_specificity_hint_q.c"
"${ROOT}/src/threshold_triangle_hint_u32.c"
"${ROOT}/src/watchdog_task_all_alive_u32.c"
"${ROOT}/src/weighted_choice_threshold_u32.c"
)
option(HW_PROFILE_MODE "Enable library cycle profiling" OFF)
set(HW_PROFILE_SOURCES)
if(HW_PROFILE_MODE)
  list(APPEND HW_PROFILE_SOURCES "hw_trace.c")
endif()
idf_component_register(SRCS "runner.c" ${HW_PROFILE_SOURCES} ${HW_TEST_SOURCES} ${HW_LIBRARY_SOURCES}
  INCLUDE_DIRS "${ROOT}/include" "${ROOT}/src" "${ROOT}/tests")
if(HW_PROFILE_MODE)
  set_source_files_properties("runner.c" PROPERTIES COMPILE_DEFINITIONS "HW_PROFILE_MODE")
endif()
set_source_files_properties("runner.c" ${HW_TEST_SOURCES} ${HW_LIBRARY_SOURCES}
  PROPERTIES COMPILE_OPTIONS "-std=gnu99;-O3;-UNDEBUG")
if(HW_PROFILE_MODE)
  set_source_files_properties(${HW_LIBRARY_SOURCES}
    PROPERTIES COMPILE_OPTIONS "-std=gnu99;-O3;-UNDEBUG;-finstrument-functions")
endif()
set_source_files_properties("${ROOT}/tests/backoff_fibonacci_u32_test_backoff.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_0)
set_source_files_properties("${ROOT}/tests/backoff_saturation_differential.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_1)
set_source_files_properties("${ROOT}/tests/classify_hysteresis_differential.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_2)
set_source_files_properties("${ROOT}/tests/classify_hysteresis_u32_hysteresis_cli.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_3)
set_source_files_properties("${ROOT}/tests/classify_hysteresis_u32_longrun.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_4)
set_source_files_properties("${ROOT}/tests/classify_hysteresis_u32_test_api_contract.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_5)
set_source_files_properties("${ROOT}/tests/control_output_slew_i32_test_slew.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_6)
set_source_files_properties("${ROOT}/tests/counter_leaky_u32_test.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_7)
set_source_files_properties("${ROOT}/tests/deadzone_soft_q_test.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_8)
set_source_files_properties("${ROOT}/tests/debounce_majority_bool_test_exhaustive.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_9)
set_source_files_properties("${ROOT}/tests/debounce_time_bool_test.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_10)
set_source_files_properties("${ROOT}/tests/direct_backoff_coverage.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_11)
set_source_files_properties("${ROOT}/tests/event_rate_limit_u32_test.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_12)
set_source_files_properties("${ROOT}/tests/event_refractory_gate_u32_test.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_13)
set_source_files_properties("${ROOT}/tests/foldback_clip_i32_test.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_14)
set_source_files_properties("${ROOT}/tests/glitch_count_u32_test.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_15)
set_source_files_properties("${ROOT}/tests/hysteresis_symmetric_i32_test_hysteresis_symmetric.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_16)
set_source_files_properties("${ROOT}/tests/input_majority7_bool_test.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_17)
set_source_files_properties("${ROOT}/tests/output_min_on_enforce_bool_test.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_18)
set_source_files_properties("${ROOT}/tests/pid_bumpless_transfer_q_test_transfer.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_19)
set_source_files_properties("${ROOT}/tests/pid_derivative_on_measurement_q_test_derivative.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_20)
set_source_files_properties("${ROOT}/tests/pid_tune_ty_pid_q_test_ty_pid.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_22)
set_source_files_properties("${ROOT}/tests/pid_tune_ty_pi_q_test_ty_pi.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_23)
set_source_files_properties("${ROOT}/tests/pid_tune_zn_pid_q_test_zn_pid.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_24)
set_source_files_properties("${ROOT}/tests/pid_tune_zn_pi_q_test_zn_pi.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_25)
set_source_files_properties("${ROOT}/tests/pid_tuning_differential.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_26)
set_source_files_properties("${ROOT}/tests/quantize_deadzone_i32_test_basic.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_27)
set_source_files_properties("${ROOT}/tests/queue_hysteresis_state_u32_test_c.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_28)
set_source_files_properties("${ROOT}/tests/retry_backoff_exponential_u32_test_basic.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_29)
set_source_files_properties("${ROOT}/tests/retry_backoff_linear_u32_test_basic.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_30)
set_source_files_properties("${ROOT}/tests/state_majority3_u32_test.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_31)
set_source_files_properties("${ROOT}/tests/state_majority5_u32_test.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_32)
set_source_files_properties("${ROOT}/tests/threshold_otsu_hint_u32_otsu_cli.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_33)
set_source_files_properties("${ROOT}/tests/threshold_otsu_hint_u32_test_otsu_c.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_34)
set_source_files_properties("${ROOT}/tests/threshold_release_time_u32_test_release_time.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_35)
set_source_files_properties("${ROOT}/tests/threshold_sensitivity_q_sensitivity_cli.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_36)
set_source_files_properties("${ROOT}/tests/threshold_sensitivity_q_test_api_contract.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_37)
set_source_files_properties("${ROOT}/tests/threshold_specificity_hint_q_specificity_cli.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_38)
set_source_files_properties("${ROOT}/tests/threshold_specificity_hint_q_test_api_contract.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_39)
set_source_files_properties("${ROOT}/tests/threshold_triangle_hint_u32_test_triangle_c.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_40)
set_source_files_properties("${ROOT}/tests/threshold_triangle_hint_u32_triangle_cli.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_41)
set_source_files_properties("${ROOT}/tests/time_state_differential.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_42)
set_source_files_properties("${ROOT}/tests/weighted_choice_threshold_u32_test.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_43)
