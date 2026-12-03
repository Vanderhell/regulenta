# Audit summary

## Public interface

- 36 public callable C99 functions, each declared in a self-contained header
  and implemented in a separate production translation unit.
- Direct automated calls cover 36/36 functions.
- Current ESP32-S3 API validation: **HW NOT VERIFIED**.

Direct calls confirm invocation by enabled tests; they are not proof of
exhaustive semantic correctness. A complete independent contract review
remains open.

## Confirmed implementation defect

Three backoff operations referred to two shared helper functions that were not
defined in the standalone library. Those operations could not link when used
independently. The missing arithmetic helpers are now private inline
implementations in `src/internal/backoff_helpers.h`. Fixed-seed and boundary
tests cover the affected operations, and strict host builds link the complete
library.

No additional production algorithm defect has been reproduced.

## Validation evidence

- GCC 16.1.0 strict C99 Debug and Release: 118/118 CTest entries passed in
  each configuration.
- MSVC 19.42.34444 and ClangCL 19.1.5 Debug/Release: 114/114 entries passed
  in the recorded matrix. The 118-entry suite has not been rerun with those
  toolchains.
- Clang undefined-behavior trap instrumentation passed the new differential
  test executables and their production implementations. A full-library
  sanitizer run is not recorded.
- Current-source ASan/UBSan and ESP32-S3 validation: **NOT VERIFIED**.
- Current API-level cycles and isolated flash, static RAM, and stack:
  **NOT MEASURED**.

## 2026-12-03 retry backoff Release-test update

- The direct tests for `regulenta_retry_backoff_linear_u32` and
  `regulenta_retry_backoff_exponential_u32` now use explicit checks, so test
  outcomes do not depend on `assert` or `NDEBUG`.
- Each test includes 100,000 fixed-seed differential cases against a distinct
  widened reference model, targeted boundaries, null-output rejection, and
  unchanged-output checks on invalid ranges. Production implementations were
  not modified.
- Updated backoff tests and the current standard CTest suite passed under GCC
  16.1.0 with strict warnings in Debug and Release (80/80 in each run;
  archived tests disabled). Other compilers, sanitizers, and hardware were not
  rerun for this update.
- Four PID tuning tests (Ziegler–Nichols and Tyreus–Luyben PI/PID) were also
  changed from `assert` to explicit active checks. They and the complete 80-test
  standard suite passed in Debug and Release. Production code was unchanged.
- Queue hysteresis test now uses active checks and covers threshold edges,
  invalid-input state preservation, and 100,000 deterministic full-width
  state transitions against an independent model. The complete standard suite
  passed 80/80 in GCC Debug and Release after this update; production code was
  unchanged.
