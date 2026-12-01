# Regulenta testing and validation

## Build commands

Tests are opt-in. The root option names are library-specific:

```sh
cmake -S . -B build -DREGULENTA_BUILD_TESTS=ON -DREGULENTA_BUILD_ARCHIVED_TESTS=ON -DREGULENTA_STRICT_WARNINGS=ON -DCMAKE_BUILD_TYPE=Debug
cmake --build build --config Debug
ctest --test-dir build -C Debug --output-on-failure
```

Use a separate build directory with `-DCMAKE_BUILD_TYPE=Release` for Release. Tests use explicit return-code checks or compile with assertions enabled (`-UNDEBUG` / `/UNDEBUG`), so checks stay active in Release.

`REGULENTA_BUILD_INT128_REFERENCE_TESTS` enables optional oracle tests using compiler-supported 128-bit integer extensions. These are not part of the portable C99 production target.

## Current direct coverage

- Public callable operations: **36/36 directly called** from CTest-enabled root tests.
- Individual C public-header checks: 36; all public headers also compile together in one C++ translation unit and link against the C library.
- Direct backoff coverage: deterministic boundary and invalid-input checks plus 100,000 fixed-seed cases for each of deterministic jitter, retry-count-fit, total delay and watchdog mask checking.
- Deadzone soft and foldback clip: each has deterministic boundary/error checks and 100,000 fixed-seed differential cases against test-local mathematical references.
- Preserved oracle suite: enabled by `REGULENTA_BUILD_ARCHIVED_TESTS`; it executes against the current library with test-only compatibility mappings. One orphan PID integral-clamp test has no matching public implementation and is not registered.

Direct-call coverage does not by itself prove full semantic or exhaustive correctness. The project has not completed a manual independent contract audit of every operation.

## Executed host results

Current source revision, GCC 16.1.0, `REGULENTA_STRICT_WARNINGS=ON`, C99: Debug and Release each passed **118/118 CTest** entries, including the backoff, classifier, time-state and PID tuning differential tests plus preserved oracle tests. Clang 22.1.8 GNU Windows target compiled and ran the new differential test programs with their production implementations under `-fsanitize=undefined -fsanitize-trap=all`; this is targeted trap instrumentation only, not a full-library sanitizer run.

The preceding full toolchain matrix, before the new test file, reported **114/114 PASS** in each configuration:

| Toolchain | Debug | Release |
|---|---:|---:|
| GCC 16.1.0 (MinGW-w64) | PASS | PASS |
| ClangCL 19.1.5 | PASS | PASS |
| MSVC 19.42.34444 | PASS | PASS |

Standalone Clang 22.1.8 was attempted with the available Windows Ninja environment, but compiler probing could not link because Windows `oldnames.lib` and `msvcrtd.lib` were unavailable to that driver. This is recorded as **NOT RUN**, not as a library failure or a pass. ClangCL supplied the executed Clang-family configurations.

GCC AddressSanitizer and UndefinedBehaviorSanitizer were **NOT RUN** locally: the installed GCC reports only the unresolved runtime names `libasan` and `libubsan`, and a compile/link probe failed because those libraries are absent. The exact pushed revision `5da10d82c001853c0490ff8f55b7069902fdd512` has Actions run [45831789237](https://github.com/Vanderhell/regulenta/actions/runs/45831789237), attempt 2. All eight jobs concluded `failure` before any job step ran; the run API exposed no logs or cause. Therefore remote GCC/Clang/MSVC and sanitizer checks are **NOT RUN**, not code-test failures and not a CI pass.

## Hardware

Current API-level ESP32-S3 result: **HW NOT VERIFIED**. The connected serial-capable device could not be conclusively identified as an authorized test board; no firmware or device data was changed. Per-API hardware checks and cycle measurements are not available for this source revision.

A historical firmware run recorded a project marker for 31 test programs. It predates this namespace/build migration and does not establish current-revision or per-API hardware coverage.
