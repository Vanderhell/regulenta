# ESP32-S3 device results: `rm_pid_tune_ty_pid_q`

## Device and method

- ESP32-S3 revision v0.2, Arduino ESP32 core 3.3.10, CPU 240 MHz; USB Serial/JTAG on COM36.
- Compared the isolated implementation with Python `Fraction` nearest-even results for `Kp=round_even(5 Ku/11)`, `Ti=round_even(11 Pu/5)`, and `Td=round_even(10 Pu/63)`.
- Each run covers every positive pair in `[1,255]^2`, signed/zero/maximum inputs and all null/alias output modes, explicit near-zero Kp/Td quantization values, Ti overflow-boundary neighbors, and 50,000 seeded full-width pairs. All failed calls must preserve output sentinels.

## Results

| Run | Cases | Mismatches | Mean call time | Maximum observed cycles |
|---:|---:|---:|---:|---:|
| 1 | 116,663 | 0 | 1.96262 us | 8,034 |
| 2 | 116,663 | 0 | 1.97914 us | 7,239 |
| 3 | 116,663 | 0 | 1.96476 us | 5,288 |
| Total | 349,989 | 0 | - | - |

Cycle maxima include interrupt variation; they are not WCET bounds. Stateless parameter conversion has no long-run drift behavior to test.

## Footprint

Complete Arduino serial harness: 278,855 bytes flash and 21,436 bytes global RAM, including runtime and USB serial. Candidate-only host GCC `-Os` evidence is 324 bytes `.text`, zero `.data`/`.bss`, and a 24-byte static frame. This is not an ESP32 candidate-only measurement.

## Embedded usefulness

Category: PID commissioning / Tyreus-Luyben tuning. Useful when commissioning explicitly selects this rule and requires deterministic standard-form `Kp`, `Ti`, and `Td`. The exact ratios avoid errors from quantized Q16.16 constants. It remains specialized because it is a narrow empirical tuning recipe; it neither establishes stability nor supplies parallel gains, anti-windup, or actuator protection.
