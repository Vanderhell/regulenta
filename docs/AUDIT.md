# Regulenta audit register

## Inventory and migration status

- Current public surface: 36 callable functions across 36 self-contained headers, each matched to one production translation unit.
- Private helper declarations in the original header set (`timeout_backoff_cap_u32`, `splitmix32_step`) were not public operations and had no matching implementation in this product source snapshot. The three backoff APIs that depended on these unresolved external helpers could not be linked independently.
- The missing helpers are now private `static inline` implementations in `src/internal/backoff_helpers.h`; their arithmetic is bounded before shifting, and the SplitMix32 word transform matches the original shared helper. The public APIs retain their argument and result contracts.
- The old 111-file public/internal header tree was preserved byte-identically under `tests/legacy_include_migration/`. Historical module test/source snapshots were moved beneath `tests/oracle/legacy_modules/` and remain opt-in.
- Two APIs received stable product names `regulenta_deadzone_soft_q` and `regulenta_foldback_clip_i32` during namespace migration. Their former spellings remain only in test compatibility mappings. Each now has direct fixed-seed and boundary tests.
- The product API and CMake targets use the `regulenta_` / `Regulenta::` namespace. The production source list is explicit.
- A whitespace- and namespace-normalized comparison of current function bodies with preserved source snapshots is identical for 35/36 APIs. The remaining deterministic-jitter body now calls private inline helpers instead of the unavailable external helpers; their SplitMix32 transform and capped-shift behavior were checked against the independent shared helper sources. No other production algorithm body changed.

## Findings

| ID | Classification | Finding | Action/evidence |
|---|---|---|---|
| R-01 | BUG | Three backoff implementations referenced two declared but undefined shared helpers, preventing standalone linking of those operations. | Replaced external references with private inline helpers. Direct enabled tests exercise the APIs; current strict GCC, ClangCL and MSVC matrices pass. |
| R-02 | TEST GAP | Four backoff/watchdog APIs lacked direct root-test calls. Two additionally renamed APIs lacked direct calls in the new root test set. | Added direct tests including deterministic boundary checks and fixed-seed 100,000-case loops. Public direct inventory is now 36/36. |
| R-03 | DOC/BUILD | Previous test documentation reported a 37-function count and obsolete generic CMake option names. | Corrected inventory to 36 implemented public callables and documented library-specific options and actual validation evidence. |
| R-04 | TEST SCOPE | One historical PID integral-clamp test has no matching public operation or implementation. | Preserved but excluded from the CTest run; not counted as an API or pass. |

## Additional current-source evidence - 2026-11-30

- Added `tests/backoff_saturation_differential.c` for exponential and Fibonacci backoff. It covers selected retry boundaries through `UINT32_MAX`, full-width deterministic samples (100,000 per API), independent uint64 references, saturation, invalid ordered bounds and output preservation. GCC 16.1.0 strict C99 Debug and Release each passed **115/115 CTest** entries.
- Targeted Clang 22.1.8 GNU Windows undefined-behavior trap instrumentation of the new test plus both production implementations passed. This is path-limited instrumentation, not full UBSan. No production defect was found and algorithms were unchanged.
- Previous MSVC/ClangCL 114/114 results predate this test addition. Current ASan, full-library UBSan, remote Actions and hardware remain unverified/not run.
- Added `tests/classify_hysteresis_differential.c`: exhaustive score arrays over values 0..3 for class counts 2..4, every current class and switch delta 0..4, plus 100,000 fixed-seed full-width cases for counts 2..8. Its independent two-pass oracle finds the global maximum first, retains current on a maximum tie, otherwise switches only when the configured margin is met. Invalid input and output preservation are checked. GCC 16.1.0 strict C99 Debug/Release full suites each passed **116/116**; targeted Clang 22.1.8 undefined-behavior trap instrumentation passed. No production bug was reproduced. The preceding complete MSVC/Clang matrix has not been rerun.
- Added `tests/time_state_differential.c` for debounce and event rate limiting. It executes 100,000 transitions per API across 1,000 deterministic state lifetimes, starts near uint32 timer wrap, uses fixed parameters per lifetime, and compares against an independent absolute uint64 time model. Exact threshold and wrap-boundary scenarios are included. GCC 16.1.0 strict C99 Debug/Release full suites each passed **117/117**; targeted Clang 22.1.8 undefined-behavior trap instrumentation passed for this test and both implementations. No production defect was found and algorithms were unchanged. Full MSVC/Clang matrix, ASan, remote Actions and hardware remain unverified/not run.
- Added `tests/pid_tuning_differential.c` for all four Tyreus-Luyben and Ziegler-Nichols PI/PID tuners. It checks 100,000 deterministic input pairs per API against exact binary-search quotient references with nearest-even distance comparisons; boundaries, rejection thresholds, pointer aliasing and atomic output preservation are included. GCC 16.1.0 strict C99 Debug/Release full suites each passed **118/118**. Targeted Clang 22.1.8 undefined-behavior trap instrumentation passed for the new test and four implementations. No production defect was reproduced; formulas were unchanged. Full MSVC/Clang matrix, ASan, remote Actions and hardware remain not run.

## Remaining audit work

- A complete independent manual review of every mathematical contract and all invalid-input/aliasing conditions remains incomplete.
- Full-library sanitizer runs have not executed locally. On commit `5da10d82c001853c0490ff8f55b7069902fdd512`, Actions run 45831789237 (attempt 2) marked all eight jobs failed before any step; the GitHub run API provided no logs or reason. Remote compiler and sanitizer checks are therefore NOT RUN, not a pass.
- Current ESP32-S3 API-level tests, cycle, flash, RAM and stack measurements remain unverified/not measured.
- Standalone Clang with the local Windows GNU-style driver could not link during toolchain probing; ClangCL Debug/Release passed.

Overall audit status: **PARTIAL**. Do not label release-ready until remaining gates are actually cleared.
