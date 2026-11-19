# ESP32-S3 device results: `rm_watchdog_task_all_alive_u32`

## Device and method

- ESP32-S3 revision v0.2, Arduino ESP32 core 3.3.10, CPU 240 MHz; USB Serial/JTAG on COM36.
- The isolated predicate is compared with an independent Python integer set-inclusion expression: required mask must be nonzero and every required bit must be present in alive mask. Extra alive bits are ignored.
- Each run exhausts all 65,536 pairs in `[0,255]^2`, tests 100 directed uint32 mask pairs including bit 31 and mixed patterns, and checks 50,000 seeded full-width pairs.

## Results

| Run | Cases | Mismatches | Mean call time | Maximum observed cycles |
|---:|---:|---:|---:|---:|
| 1 | 115,636 | 0 | 0.09127 µs | 3,594 |
| 2 | 115,636 | 0 | 0.09325 µs | 4,100 |
| 3 | 115,636 | 0 | 0.09272 µs | 3,501 |
| Total | 346,908 | 0 | — | — |

All fail-closed empty-mask, required-bit inclusion, and extra-bit cases matched. Maximum observed cycles include interrupt/measurement variation and are not WCET guarantees.

## Footprint

Complete Arduino serial harness: 278,339 bytes flash and 21,436 bytes global RAM, including runtime and USB serial test code; not isolated function cost.

## Purpose and category

Category: RTOS/watchdog task-mask supervision. Checks whether all bits in a nonempty required-task set are present in an alive mask.

## Limitations

The predicate does not establish that heartbeats are fresh, synchronized, or mapped to the correct tasks; it only checks mask inclusion. Callers must clear stale bits and handle races/task identity. A direct inline mask expression may be simpler for a one-off call. Device tests sample full-width masks after exhausting the reduced domain; timing is not WCET.
