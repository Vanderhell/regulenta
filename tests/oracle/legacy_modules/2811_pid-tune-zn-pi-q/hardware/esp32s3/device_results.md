# ESP32-S3 device results: `rm_pid_tune_zn_pi_q`

## Device and method

- ESP32-S3 revision v0.2, Arduino ESP32 core 3.3.10, CPU 240 MHz; USB Serial/JTAG on COM36.
- The isolated implementation is checked against Python `Fraction` for exact `Kp=round_even(9 Ku/20)` and `Ti=round_even(5 Pu/6)`. Invalid nonpositive inputs, null pointers and aliased outputs must fail while preserving both output sentinels.
- Each run tests all 65,025 positive pairs in `[1,255]^2`, 484 directed signed/zero/maximum and output-mode combinations, and 50,000 seeded full-width pairs.

## Results

| Run | Cases | Mismatches | Mean call time | Maximum observed cycles |
|---:|---:|---:|---:|---:|
| 1 | 115,509 | 0 | 1.41573 µs | 7,087 |
| 2 | 115,509 | 0 | 1.44271 µs | 6,990 |
| 3 | 115,509 | 0 | 1.44307 µs | 5,052 |
| Total | 346,527 | 0 | — | — |

Both output parameters, nearest-even ties, invalid status and transactional sentinel preservation matched. Maximum observed cycles include interrupt variation and are not WCET guarantees.

## Footprint

Complete Arduino serial harness: 278,615 bytes flash and 21,436 bytes global RAM, including runtime/USB serial. Candidate host `-Os` evidence reports 224 bytes text and 8 bytes stack; harness is not candidate-only cost.

## Purpose and category

Category: PID commissioning / classical Ziegler–Nichols PI tuning. Returns standard-form proportional gain `Kp` and integral time `Ti` from ultimate gain and oscillation period.

## Limitations

The heuristic assumes a safe, sustained relay oscillation and valid amplitudes/period. It returns `Ti`, not parallel-form `Ki`; callers must preserve units when converting timer ticks. It does not establish closed-loop stability, anti-windup or actuator limits. Device trials sample full int32 values but do not exhaust the domain; timing is not WCET.
