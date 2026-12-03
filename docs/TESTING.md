# Regulenta testing and validation

## Build commands

Tests are opt-in. The root option names are library-specific:

```sh
cmake -S . -B build -DREGULENTA_BUILD_TESTS=ON -DREGULENTA_STRICT_WARNINGS=ON -DCMAKE_BUILD_TYPE=Debug
cmake --build build --config Debug
ctest --test-dir build -C Debug --output-on-failure
```

Use a separate build directory with `-DCMAKE_BUILD_TYPE=Release` for Release. Tests use explicit return-code checks or compile with assertions enabled (`-UNDEBUG` / `/UNDEBUG`), so checks stay active in Release.

## Current direct coverage

- Public callable operations: **36/36 directly called** from CTest-enabled root tests.
- Individual C public-header checks: 36; all public headers also compile together in one C++ translation unit and link against the C library.
- Direct backoff coverage: deterministic boundary and invalid-input checks plus 100,000 fixed-seed cases for each of deterministic jitter, retry-count-fit, total delay and watchdog mask checking.
- Deadzone soft and foldback clip: each has deterministic boundary/error checks and 100,000 fixed-seed differential cases against test-local mathematical references.
- Symmetric hysteresis: exhaustive small-range transitions, exact lower/upper threshold checks, extreme centers/radii, invalid-input preservation, and 100,000 deterministic full-width transitions against a widened mathematical state-transition reference. Its checks use explicit return-code handling and remain active in Release.
- Threshold release timer: explicit state-sequence checks across `UINT32_MAX` wrap, threshold cancellation, exact delay expiry, invalid-state preservation and 100,000 deterministic state transitions against an independent contract model. Its checks use explicit return-code handling and remain active in Release.
- Linear retry backoff: boundary and invalid-input/output-preservation checks plus 100,000 fixed-seed cases compared with a widened `uint64_t` formula `min(initial + index * increment, maximum)`. Checks remain active in Release.
- Exponential retry backoff: boundary and invalid-input/output-preservation checks plus 100,000 fixed-seed cases compared with an independent `uint64_t` repeated-doubling model capped at the requested maximum. Checks remain active in Release.
- Ziegler–Nichols and Tyreus–Luyben PI/PID tuning: the four direct test programs use explicit failure checks in Debug and Release, with documented coefficient vectors, invalid inputs, output preservation and pointer alias rejection.
- Queue hysteresis: exact lower/upper threshold transitions, invalid threshold ordering and null-state handling, plus 100,000 fixed-seed full-width transitions against a separate state-machine model; checks remain active in Release.
- The reference tests execute against the current public library. One PID integral-clamp case has no matching public API and is not registered.

Direct-call coverage does not by itself prove full semantic or exhaustive correctness. The project has not completed a manual independent contract audit of every operation.

## Executed host results

GCC 16.1.0 with strict C99 warnings: Debug and Release each passed **80/80 CTest** entries in the current standard suite (`REGULENTA_BUILD_ARCHIVED_TESTS=OFF`), including the updated backoff and PI/PID tuning tests. Clang 22.1.8 GNU Windows target compiled and ran the added differential test programs with their production implementations under `-fsanitize=undefined -fsanitize-trap=all`; this is targeted trap instrumentation, not a full-library sanitizer run. An earlier build including preserved archived tests reported 118/118; it is a separate configuration.

The recorded MSVC and ClangCL matrix reported **114/114 PASS** in each configuration before the two retry backoff tests were strengthened:

| Toolchain | Debug | Release |
|---|---:|---:|
| GCC 16.1.0 (MinGW-w64) | PASS | PASS |
| ClangCL 19.1.5 | PASS | PASS |
| MSVC 19.42.34444 | PASS | PASS |

AddressSanitizer and whole-library UndefinedBehaviorSanitizer: **NOT RUN**. The latest 80-entry standard suite has not been rerun with MSVC or ClangCL. The retry backoff tests and full standard CTest suite passed with strict GCC 16.1.0 in Debug and Release after the test updates.

## Hardware

Current API-level ESP32-S3 result: **HW NOT VERIFIED**. Per-API hardware checks and cycle measurements are not available for the current source revision.
