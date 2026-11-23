# Regulenta Testing

## Reproduce the strict C99 host checks

```sh
cmake -S . -B build -DBUILD_TESTING=ON -DSTRICT_WARNINGS=ON -DCMAKE_BUILD_TYPE=Debug
cmake --build build --config Debug
ctest --test-dir build -C Debug --output-on-failure
cmake -S . -B build-release -DBUILD_TESTING=ON -DSTRICT_WARNINGS=ON -DCMAKE_BUILD_TYPE=Release
cmake --build build-release --config Release
ctest --test-dir build-release -C Release --output-on-failure
```

## Recorded host results (2026-11-23)

- GCC 16.1.0 Debug/Release: PASS (74 / 74 CTest entries).
- Clang 22.1.8 Debug/Release: PASS (74 / 74 CTest entries).
- MSVC Debug/Release: PASS / PASS (local project run plus private Actions for projects with remotes).
- GCC 13.3.0 ASan/UBSan: PASS / PASS on the current source revision (Ubuntu 24.04 via WSL locally or private Actions).
- Root CTest C source files: 37.
- Direct-call inventory: 30/37 names occur in root CTest source files; 32 have a direct call in preserved module test sources; 5 have no located direct call.

The call inventory is syntactic evidence, not a review of test assertions, oracle independence, or semantic completeness. CMake currently enables compatible module test sources by default; project test status is reported separately and must be checked before treating any source call as validated. Release checks remain active through `-UNDEBUG` (GCC/Clang) or `/UNDEBUG` (MSVC) on test targets.

## ESP32-S3 evidence

- Current hardware status: `HW NOT VERIFIED`; COM36 was not present in the current device inventory on 2026-11-23. No device was modified.
- Individual per-API hardware checks, cycle counts and isolated memory measurements: NOT RUN.
- Any project marker below is historical project-suite evidence from 2026-11-19, not current hardware verification.

- Device: COM36, ESP32-S3 revision 0.2, configured at 240 MHz with 16 MB flash and 8 MB PSRAM.
- Project marker: `REGULENTA_ALL31_PASS` — 31 compiled root-test programs reported PASS.
- This run exercises project test programs; it does not report a separately identified hardware test for every public API.
- Archived tests outside the root CTest wiring are not covered by this result.
