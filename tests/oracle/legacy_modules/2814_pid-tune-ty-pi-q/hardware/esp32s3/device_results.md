# ESP32-S3 device results: `rm_pid_tune_ty_pi_q`

## Device and method

- ESP32-S3 revision v0.2, Arduino ESP32 core 3.3.10, CPU 240 MHz; USB Serial/JTAG on COM36.
- Compared against an independent Python `Fraction` oracle for `Kp=round_even(5 Ku/16)` and `Ti=round_even(11 Pu/5)`. A call must fail transactionally if Ti exceeds INT32_MAX, any input is nonpositive, an output pointer is null, or the two output pointers alias.
- Each run covers all 65,025 positive pairs in `[1,255]^2`, directed signed/zero/maximum and pointer-mode combinations, values 976128928 through 976128934 around the Ti overflow boundary, and 50,000 seeded full-width pairs.

## Results

| Run | Cases | Mismatches | Mean call time | Maximum observed cycles |
|---:|---:|---:|---:|---:|
| 1 | 115,817 | 0 | 0.85970 us | 4,634 |
| 2 | 115,817 | 0 | 0.86828 us | 4,899 |
| 3 | 115,817 | 0 | 0.85924 us | 4,905 |
| Total | 347,451 | 0 | - | - |

Observed cycle maxima include interrupt variation and are not WCET guarantees. The exact boundary probes confirmed 976128930 rounds to the largest in-range even integer and 976128931 rounds above INT32_MAX, with outputs unchanged on rejection.

## Footprint

Complete Arduino serial harness: 278,595 bytes flash and 21,436 bytes global RAM, including Arduino and USB runtime. Candidate-only host GCC `-Os` evidence is 240 bytes `.text`, zero `.data`/`.bss`, and an 8-byte static frame. This is not an ESP32 candidate-only measurement.

## Embedded usefulness

Category: PI commissioning / Tyreus-Luyben tuning. Useful when the plant is being tuned with this specific ultimate-gain rule and a deterministic standard-form Kp/Ti pair is needed. It is not a universal tuning recommendation, does not return parallel Ki, assess plant stability, or impose actuator/anti-windup safeguards. Its narrow commissioning scope keeps it specialized.
