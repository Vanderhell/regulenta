#ifdef HW_PROFILE_MODE
void hw_trace_dump(void);
#endif
#include <stdio.h>
#include <stddef.h>
typedef int (*hw_test_fn)(void);
typedef struct { const char *name; hw_test_fn run; } hw_test_case;
int hw_test_0(void);
static int invoke_0(void) { return hw_test_0(); }
int hw_test_1(void);
static int invoke_1(void) { return hw_test_1(); }
int hw_test_2(void);
static int invoke_2(void) { return hw_test_2(); }
int hw_test_3(void);
static int invoke_3(void) { return hw_test_3(); }
int hw_test_4(void);
static int invoke_4(void) { return hw_test_4(); }
int hw_test_5(void);
static int invoke_5(void) { return hw_test_5(); }
int hw_test_6(void);
static int invoke_6(void) { return hw_test_6(); }
int hw_test_7(void);
static int invoke_7(void) { return hw_test_7(); }
int hw_test_8(void);
static int invoke_8(void) { return hw_test_8(); }
int hw_test_9(void);
static int invoke_9(void) { return hw_test_9(); }
int hw_test_10(void);
static int invoke_10(void) { return hw_test_10(); }
int hw_test_11(void);
static int invoke_11(void) { return hw_test_11(); }
int hw_test_12(void);
static int invoke_12(void) { return hw_test_12(); }
int hw_test_13(void);
static int invoke_13(void) { return hw_test_13(); }
int hw_test_14(void);
static int invoke_14(void) { return hw_test_14(); }
int hw_test_15(void);
static int invoke_15(void) { return hw_test_15(); }
int hw_test_16(void);
static int invoke_16(void) { return hw_test_16(); }
int hw_test_17(void);
static int invoke_17(void) { return hw_test_17(); }
int hw_test_18(void);
static int invoke_18(void) { return hw_test_18(); }
int hw_test_19(void);
static int invoke_19(void) { return hw_test_19(); }
int hw_test_20(void);
static int invoke_20(void) { return hw_test_20(); }
int hw_test_22(void);
static int invoke_22(void) { return hw_test_22(); }
int hw_test_23(void);
static int invoke_23(void) { return hw_test_23(); }
int hw_test_24(void);
static int invoke_24(void) { return hw_test_24(); }
int hw_test_25(void);
static int invoke_25(void) { return hw_test_25(); }
int hw_test_26(void);
static int invoke_26(void) { return hw_test_26(); }
int hw_test_27(void);
static int invoke_27(void) { return hw_test_27(); }
int hw_test_28(void);
static int invoke_28(void) { return hw_test_28(); }
int hw_test_29(void);
static int invoke_29(void) { return hw_test_29(); }
int hw_test_30(void);
static int invoke_30(void) { return hw_test_30(); }
int hw_test_31(void);
static int invoke_31(void) { return hw_test_31(); }
int hw_test_32(void);
static int invoke_32(void) { return hw_test_32(); }
int hw_test_33(void);
static int invoke_33(void) { return hw_test_33(); }
int hw_test_34(void);
static int invoke_34(void) { return hw_test_34(); }
int hw_test_35(void);
static int invoke_35(void) { return hw_test_35(); }
int hw_test_36(void);
static int invoke_36(void) { return hw_test_36(); }
int hw_test_37(void);
static int invoke_37(void) { return hw_test_37(); }
int hw_test_38(void);
static int invoke_38(void) { return hw_test_38(); }
int hw_test_39(void);
static int invoke_39(void) { return hw_test_39(); }
int hw_test_40(void);
static int invoke_40(void) { return hw_test_40(); }
int hw_test_41(void);
static int invoke_41(void) { return hw_test_41(); }
int hw_test_42(void);
static int invoke_42(void) { return hw_test_42(); }
int hw_test_43(void);
static int invoke_43(void) { return hw_test_43(); }
static const hw_test_case tests[] = {
  { "backoff_fibonacci_u32_test_backoff", invoke_0 },
  { "backoff_saturation_differential", invoke_1 },
  { "classify_hysteresis_differential", invoke_2 },
  { "classify_hysteresis_u32_hysteresis_cli", invoke_3 },
  { "classify_hysteresis_u32_longrun", invoke_4 },
  { "classify_hysteresis_u32_test_api_contract", invoke_5 },
  { "control_output_slew_i32_test_slew", invoke_6 },
  { "counter_leaky_u32_test", invoke_7 },
  { "deadzone_soft_q_test", invoke_8 },
  { "debounce_majority_bool_test_exhaustive", invoke_9 },
  { "debounce_time_bool_test", invoke_10 },
  { "direct_backoff_coverage", invoke_11 },
  { "event_rate_limit_u32_test", invoke_12 },
  { "event_refractory_gate_u32_test", invoke_13 },
  { "foldback_clip_i32_test", invoke_14 },
  { "glitch_count_u32_test", invoke_15 },
  { "hysteresis_symmetric_i32_test_hysteresis_symmetric", invoke_16 },
  { "input_majority7_bool_test", invoke_17 },
  { "output_min_on_enforce_bool_test", invoke_18 },
  { "pid_bumpless_transfer_q_test_transfer", invoke_19 },
  { "pid_derivative_on_measurement_q_test_derivative", invoke_20 },
  { "pid_tune_ty_pid_q_test_ty_pid", invoke_22 },
  { "pid_tune_ty_pi_q_test_ty_pi", invoke_23 },
  { "pid_tune_zn_pid_q_test_zn_pid", invoke_24 },
  { "pid_tune_zn_pi_q_test_zn_pi", invoke_25 },
  { "pid_tuning_differential", invoke_26 },
  { "quantize_deadzone_i32_test_basic", invoke_27 },
  { "queue_hysteresis_state_u32_test_c", invoke_28 },
  { "retry_backoff_exponential_u32_test_basic", invoke_29 },
  { "retry_backoff_linear_u32_test_basic", invoke_30 },
  { "state_majority3_u32_test", invoke_31 },
  { "state_majority5_u32_test", invoke_32 },
  { "threshold_otsu_hint_u32_otsu_cli", invoke_33 },
  { "threshold_otsu_hint_u32_test_otsu_c", invoke_34 },
  { "threshold_release_time_u32_test_release_time", invoke_35 },
  { "threshold_sensitivity_q_sensitivity_cli", invoke_36 },
  { "threshold_sensitivity_q_test_api_contract", invoke_37 },
  { "threshold_specificity_hint_q_specificity_cli", invoke_38 },
  { "threshold_specificity_hint_q_test_api_contract", invoke_39 },
  { "threshold_triangle_hint_u32_test_triangle_c", invoke_40 },
  { "threshold_triangle_hint_u32_triangle_cli", invoke_41 },
  { "time_state_differential", invoke_42 },
  { "weighted_choice_threshold_u32_test", invoke_43 },
};
void app_main(void) {
  unsigned passed=0u, first_failed=0u;
  const unsigned total=(unsigned)(sizeof(tests)/sizeof(tests[0]));
  printf("HW_RUNNING|total=%u\n",total);
  for (unsigned i=0u; i<total; ++i) {
    const int rc=tests[i].run();
    if (rc==0) { ++passed; printf("HW_TEST_PASS|index=%u|test=%s\n",i+1u,tests[i].name); }
    else { if(first_failed==0u) first_failed=i+1u; printf("HW_FAIL|index=%u|test=%s|rc=%d\n",i+1u,tests[i].name,rc); }
  }
  if (passed==total) printf("REGULENTA_HW_ALL_PASS|passed=%u/%u|first_failed=0\n",passed,total);
  else printf("REGULENTA_HW_FAIL|passed=%u/%u|first_failed=%u\n",passed,total,first_failed);
#ifdef HW_PROFILE_MODE
  hw_trace_dump();
#endif
}
