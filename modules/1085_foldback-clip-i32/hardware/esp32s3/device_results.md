# ESP32-S3 results: `rm_foldback_clip_i32`

## Device and build

- ESP32-S3 MAC `3c:0f:02:d9:76:f0` on COM36, CPU 240 MHz, USB Serial/JTAG.
- Arduino CLI 1.4.1 / ESP32 core 3.3.10 Xtensa build and upload PASS.
- Full harness firmware 280,187 bytes flash (21% of 1,310,720), 21,492 bytes global RAM (6% of 327,680), including runtime and test transport.

## On-device tests

Three reset sessions each tested 20,000 `(input, limit)` pairs. The independent Python `Fraction` oracle evaluates the modulo period `4*limit` and piecewise triangle-wave reflection exactly. Inputs include signed endpoints, limits 1/2/10/`INT32_MAX`, and deterministic full-width random pairs. All 60,000 returned values matched; framed transport checks passed.

| Run | Cases | Mean cycles/call | Max observed |
|---:|---:|---:|---:|
| 1 | 20,000 | 160.61 | 5,959 |
| 2 | 20,000 | 158.99 | 4,291 |
| 3 | 20,000 | 158.69 | 5,969 |
| Total | 60,000 | 159.43 | 5,969 |

At 240 MHz, aggregate mean is 0.664 microseconds/call. Maximum readings are interrupt-affected outliers, not hard real-time WCET evidence.

## Host and compiler evidence

GCC strict test passed 4,194,332 exhaustive/property cases and 28 selected full-width endpoints. Python `Fraction` oracle passed 100,028 full-width cases. Clang strict syntax, clang-cl `/W4 /WX` implementation object and Xtensa firmware builds passed. UBSan could not link because MinGW lacks `libubsan`.

Host GCC `-O2`: 5,000,000 calls in 68 ms (one run). GCC `-Os` object text: 176 bytes.

## Embedded fit

Useful for intentional foldback distortion or bounded periodic waveform generation where exact integer reflection is wanted. It is unsafe as a protection clamp because it reverses the signal repeatedly. The target has variable signed 64-bit remainder cost; high-rate waveform generation may favor a phase accumulator/table, while safety limits should use ordinary saturation.
