# ESP32-S3 device results: `rm_input_majority7_bool`

## Device and method

- ESP32-S3 revision v0.2, Arduino ESP32 core 3.3.10, CPU 240 MHz; USB Serial/JTAG on COM36.
- The isolated C function was checked against an independent Python population-count oracle (`true_count >= 4`). Every 7-bit tuple was tested in each run, including every distinct placement at the 3/4-input threshold, followed by 100,000 seeded masks.

## Results

| Run | Cases | Mismatches | Mean call time | Maximum observed cycles |
|---:|---:|---:|---:|---:|
| 1 | 100,198 | 0 | 0.00873 µs | 2,603 |
| 2 | 100,198 | 0 | 0.00880 µs | 2,448 |
| 3 | 100,198 | 0 | 0.00952 µs | 3,348 |
| Total | 300,594 | 0 | — | — |

All Boolean outputs matched. The cycle maxima include measurement/interrupt variation; this branchless Boolean operation has no input-dependent loop, but these observations are not a formal WCET bound.

## Footprint

Complete Arduino serial harness: 278,335 bytes flash and 21,436 bytes global RAM, including Arduino runtime and USB serial test code; not candidate-only size.

## Purpose and category

Category: fixed-channel quorum / digital fault aggregation. Returns the equal-weight majority of seven simultaneous Boolean channels using the 4-of-7 threshold.

## Limitations

All inputs are assumed present, valid, simultaneous, and equally trusted. The function provides no temporal filtering, diagnostics, weighted voting, or missing-channel policy. For a single use, a local count expression may be simpler. Device trials exhaust the Boolean domain; timing is measured, not WCET.
