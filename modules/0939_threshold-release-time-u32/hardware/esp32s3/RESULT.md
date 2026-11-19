# ESP32-S3 result: `rm_threshold_release_time_u32`

## Disposition and category

**SPECIALIZED; isolated.** Category: caller-owned time-based state filter with immediate assertion and delayed release for a Boolean threshold.

## Board and differential evidence

- Board: RoundMath ESP32-S3 Dongle v0.2, ESP32-S3 LX7 at 240 MHz; Arduino ESP32 core 3.3.10. Firmware was flashed to COM36 and flash hash verified.
- 210,380 event transitions matched an independent Python arbitrary-precision integer oracle with explicit uint32 modular timestamp subtraction: 2,592 exhaustive four-event traces (all 4-sample Boolean sequences, increments 0..2, both starting states), tick-wrap and half-range discontinuities, delay limit cases, invalid state/delay checks, 100,000 seeded stateful events, and a separate 100,000-event periodic sequence spanning timestamp wrap.
- Null state and invalid-delay startup checks passed. Invalid pending-state encodings were rejected without changing any state field. Immediate assertion, release exactly at the requested delay, release cancellation on a true sample, wraparound, and ambiguous elapsed-time rebasing all matched the oracle.
- Existing strict GCC C99 host tests passed. Strict Xtensa GCC `-Wconversion -Werror`, Clang, and clang-cl source compilation passed. MSVC linking is unavailable because the Windows SDK libraries are not installed.
- ASan and UBSan cannot link with the installed MinGW toolchain (`-lasan` and `-lubsan` missing).
- Stateful long-run test: 100,000 transitions with repeated immediate assertion/delayed release while the uint32 clock crosses wrap; exact state match throughout.

## Measured cost

- Target timing: 73 cycles/call, approximately 0.304 microseconds at 240 MHz. Includes the loop and volatile sample/time inputs.
- Xtensa GCC 14.2.0 at `-Os`: 102 B `.text`, zero `.data`/`.bss`, 32 B reported static stack. Caller-owned state occupies 8 B on this tested ABI.
- Complete Arduino test firmware: 310,272 B flash, 22,184 B globals; startup free heap 352,636 B. Whole-image values include the Arduino runtime and serial test harness.
- Host GCC `-O2` five-million-call benchmark: release-only 0.021 s; existing dual-edge debounce 0.021 s. The contracts differ, so timings are contextual only.

## Embedded usefulness

**Useful when:** an alarm or fault must assert immediately but should remain active through brief sensor dropouts before clearing; useful for thermal and motor fault release persistence, ADC thresholds, and control alarms.

**Not useful when:** assertion and release should both be qualified by stability, an RTOS callback timer is already the clearer scheduling mechanism, or the caller already maintains a different threshold policy. Use `rm_debounce_time_bool` when both edges require symmetric debounce.

## Redundancy analysis and rationale

The production `rm_debounce_time_bool` delays both assertion and release; this primitive asserts immediately and delays only release, so it is not a duplicate. It also retains an exact modulo-time rule: delays are limited to the half range, and elapsed values beyond that range restart the pending interval rather than causing a false release. Keep SPECIALIZED for this common asymmetric alarm contract; it is not integrated into the public API.
