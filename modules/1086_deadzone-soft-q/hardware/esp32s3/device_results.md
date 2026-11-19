# ESP32-S3 results: `rm_deadzone_soft_q`

## Device and build

- ESP32-S3 MAC `3c:0f:02:d9:76:f0`, COM36, CPU 240 MHz, USB Serial/JTAG.
- Arduino CLI 1.4.1 / ESP32 core 3.3.10 Xtensa build and upload PASS.
- Full test firmware 280,099 bytes flash (21% of 1,310,720), 21,492 bytes global RAM (6% of 327,680), including runtime and USB harness.

## Device differential results

Three reset sessions each checked 20,000 `(input_raw, deadzone_raw)` cases against an independent Python exact-integer/Fraction specification. Cases include `INT32_MIN/MAX`, thresholds 0/1/2/`INT32_MAX`, values at equality and immediately outside, and deterministic full-width random pairs. All 60,000 results matched; protocol framing passed.

| Run | Calls | Mean cycles/call | Max observed |
|---:|---:|---:|---:|
| 1 | 20,000 | 21.43 | 4,297 |
| 2 | 20,000 | 21.21 | 3,556 |
| 3 | 20,000 | 21.37 | 3,593 |
| Total | 60,000 | 21.34 | 4,297 |

At 240 MHz the mean is 0.089 microseconds/call. The large maxima are interrupt-affected outliers, not a hard real-time WCET bound.

## Host and compiler evidence

GCC strict C99 test passed 8,388,658 exhaustive/property cases, signed endpoint/threshold cases, and invalid-argument output-preservation checks. Python exact oracle passed 200,063 deterministic full-width cases. Clang strict syntax, clang-cl `/W4 /WX`, and Xtensa build passed. UBSan could not link because MinGW lacks `libubsan`.

Host GCC `-O2`: 10,000,000 calls in 61 ms (single run). GCC `-Os` object text: 144 bytes.

## Embedded fit

This is a very small continuous deadzone transform for raw fixed-point sensor, motor-control or DSP signals; it returns zero inside the closed deadzone and subtracts the threshold outside. It does not restore the original magnitude, unlike deadzone compensation. A local compare/subtract is similarly cheap when the named contract is not reusable; use hysteresis or a noise estimator when stateful rejection is desired.
