# ESP32-S3 result: `rm_hysteresis_symmetric_i32`

## Disposition and category

**SPECIALIZED; isolated.** Category: stateful Schmitt hysteresis with caller-owned Boolean state and a symmetric center/radius threshold pair.

## Board and differential evidence

- Board: RoundMath ESP32-S3 Dongle v0.2, ESP32-S3 LX7 at 240 MHz; Arduino ESP32 core 3.3.10. Firmware was flashed to COM36 and flash hash verified.
- 205,718 transitions matched an independent Python arbitrary-precision integer oracle: 5,712 compact exhaustive center/radius/input/state cases, four directed extrema, 100,000 seeded full-width inputs and initial states, a 100,000-step caller-state sequence alternating `INT32_MIN` and `INT32_MAX`, and two zero-radius invalid calls.
- Startup checks also verified null state rejection, `INT32_MIN/MAX` threshold-edge behavior, and that zero radius preserves either initial state. No mismatches or state-transition failures.
- Existing strict GCC C11 host test passed. Strict Xtensa GCC `-Wconversion -Werror`, Clang, and clang-cl source compilation passed. MSVC linking is unavailable in this environment.
- ASan and UBSan were attempted in the established host toolchain but cannot link because MinGW lacks `-lasan` and `-lubsan`.
- Long-run test: 100,000 alternating extreme inputs with caller-owned state; exact oracle match throughout.

## Measured cost

- Target timing: 52 cycles/call, about 0.217 microseconds at 240 MHz. The loop includes volatile input loads and loop overhead.
- Xtensa GCC 14.2.0 at `-Os`: 89 B `.text`, zero `.data`/`.bss`, 32 B reported static stack.
- Complete Arduino test image: 310,108 B flash, 22,184 B globals; startup free heap 352,636 B. Whole-image measurements include Arduino runtime and serial harness.
- Host GCC `-O2` five-million-call benchmark: symmetric API 0.015 s; precomputed `rm_debounce_dual_threshold_i32` baseline 0.014 s with the same state sink. Host times are not MCU estimates.

## Embedded usefulness

**Useful when:** a sensor, thermostat, or controller needs hysteresis centered on a signed reference with unsigned radius, especially when center/radius arithmetic may cross `INT32_MIN/MAX`. Out-of-range mathematical thresholds remain unreachable rather than wrapping or becoming reachable by clipping.

**Not useful when:** callers already hold representable lower and upper thresholds, require asymmetric switching, need multiple states, or need a different invalid-input policy. Use `rm_debounce_dual_threshold_i32` for precomputed representable bounds.

## Redundancy analysis and rationale

The existing dual-threshold primitive implements the state transition once two int32 bounds are supplied, but it cannot directly express a symmetric pair whose mathematical bound lies outside int32. Clipping an unreachable bound can alter behavior at an endpoint; for example, active state with `center=INT32_MIN, radius=1` must stay active for all representable inputs. The symmetric API computes in int64, preserves that exact reachability contract, and rejects radius zero without mutating caller state. Keep SPECIALIZED for this safer centered contract; use the dual-threshold API when bounds are already valid.
