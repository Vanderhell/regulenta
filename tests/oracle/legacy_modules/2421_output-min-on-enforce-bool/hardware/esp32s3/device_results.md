# ESP32-S3 device results: `rm_output_min_on_enforce_bool`

## Device and method

- ESP32-S3 revision v0.2, Arduino ESP32 core 3.3.10, CPU 240 MHz; USB Serial/JTAG on COM36.
- The isolated C implementation is checked step-by-step against a Python state machine oracle. Each run applies 100,000 persistent state transitions with bounded forward tick gaps across uint32 rollover and a fixed minimum-on threshold for each energized interval. Directed cases test off just before expiry, exact inclusive expiry, zero duration, and rollover. Another 1,000 cases exercise invalid state encodings, overlarge duration, null state/output, and unchanged state/result on failure.

## Results

| Run | Cases | Mismatches | Mean call time | Maximum observed cycles |
|---:|---:|---:|---:|---:|
| 1 | 101,007 | 0 | 0.56866 µs | 4,663 |
| 2 | 101,007 | 0 | 0.44801 µs | 4,372 |
| 3 | 101,007 | 0 | 0.67335 µs | 4,664 |
| Total | 303,021 | 0 | — | — |

All return values, persistent state fields, rollover elapsed calculations, and failure preservation matched the oracle. Timing variation includes transport/interrupt effects in observed cycle maxima; these are not WCET guarantees.

## Footprint

Complete Arduino serial harness: 278,583 bytes flash and 21,444 bytes global RAM, including Arduino runtime and USB serial support. This is not candidate-only footprint; the caller-owned state is 8 bytes on the tested ABI.

## Purpose and category

Category: stateful output dwell control / equipment anti-short-cycle policy. Turns on immediately and delays an off command until the configured energized duration has elapsed.

## Limitations

Minimum duration must stay fixed while on; caller must meet the timer update bounds and issue the first off request before an entire uint32 cycle elapses. The helper only produces a Boolean command and cannot prove a relay or motor physically changed state. Delayed off is unsafe wherever immediate shutdown is required; provide an independent emergency-off path. Device runs test a deterministic long trace, not every possible state/request/timer sequence.
