# ESP32-S3 device results: `rm_pid_tune_zn_pid_q`

## Device and method

- ESP32-S3 revision v0.2, Arduino ESP32 core 3.3.10, CPU 240 MHz; USB Serial/JTAG on COM36.
- Tested the isolated C implementation against Python `Fraction` nearest-even arithmetic for `Kp=round_even(3 Ku/5)`, `Ti=round_even(Pu/2)`, and `Td=round_even(Pu/8)`.
- Each run covered every positive pair in `[1,255]^2`, 1,183 directed signed/zero/maximum and null/alias output cases, and 50,000 seeded full-width input pairs. Invalid calls checked all output sentinels remained unchanged.

## Results

| Run | Cases | Mismatches | Mean call time | Maximum observed cycles |
|---:|---:|---:|---:|---:|
| 1 | 116,208 | 0 | 0.76212 us | 4,925 |
| 2 | 116,208 | 0 | 0.75790 us | 4,881 |
| 3 | 116,208 | 0 | 0.75676 us | 4,689 |
| Total | 348,624 | 0 | - | - |

Observed cycle maxima include interrupt variation and do not constitute WCET guarantees. No long-run drift test applies to this stateless conversion.

## Footprint

Complete Arduino serial harness: 278,707 bytes flash and 21,436 bytes global RAM, including runtime and USB serial support. Candidate-only host GCC `-Os` evidence is 292 bytes `.text` and 24-byte static frame (see the experiment benchmark record); this is not an ESP32 candidate-only measurement.

## Embedded usefulness

Category: PID commissioning / classical Ziegler-Nichols tuning. Useful when a controller deliberately uses the ultimate-gain PID rule and needs bounded, deterministic standard-form coefficients during commissioning. Avoid for plants where sustained oscillation is unsafe, where the empirical rule is unsuitable, or where another tuning method / parallel-form output is required. It does not establish stability, enforce actuator constraints, or provide anti-windup.
