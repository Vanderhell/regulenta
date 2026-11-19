# ESP32-S3 result: rm_state_majority5_u32

## Disposition and purpose

**SPECIALIZED.** A fixed-size strict categorical quorum of five `uint32_t` state observations. It is useful for small redundant sensor/state voting groups where exactly three matching readings are required before accepting a state. The board ran the isolated candidate implementation copied from this candidate's research implementation; no production API integration was made.

## Contract exercised

A majority exists iff some input value occurs at least three times. On success, `has_majority` is true and `majority` is that value. Without a majority, the call succeeds with `has_majority=false` and preserves `majority`. Either null output pointer makes the call fail and leaves any supplied output unchanged. Inputs span the full `uint32_t` domain; the function is stateless and performs no arithmetic susceptible to overflow.

## ESP32-S3 validation

- Board: RoundMath ESP32-S3 Dongle v0.2, COM36, Xtensa LX7 at 240 MHz; firmware compiled and flashed successfully with Arduino ESP32 core 3.3.10.
- Device stream checked record-by-record against an independent Python occurrence-count oracle: all 1,024 tuples over `{0,1,2,3}` and 4,096 fixed-seed full-width/boundary-biased tuples passed.
- For the first 64 seeded tuples, all 120 permutations of the five input positions were exercised on-board (7,680 permutation calls); result/flag invariance and no-majority output preservation passed.
- Additional on-device null-output tests passed. Firmware reported zero failures.
- Full test firmware image: 310,936 B flash (23% of 1,310,720 B available); globals 22,192 B (6% of 327,680 B); free heap reported 352,628 B after the run. The firmware footprint includes Arduino/serial test harness and is not the primitive-only cost.
- Firmware verification run took 11,692,043 us, dominated by serial exchange of 5,120 individual records and ACK pacing.
- ESP32-S3 cycle counter averaged 270 cycles/call on all-distinct/no-majority inputs and 86 cycles/call when the first value reached a 3-of-5 majority. At 240 MHz these are approximately 1.125 us and 0.358 us. These are board measurements, not worst-case timing guarantees across clock/power configurations.

## Host and footprint evidence

- Candidate pytest suite: 1 passed; its Python differential coverage includes exhaustive 4^5 tuples, 5,000 boundary-biased inputs, and 100,000 deterministic full-width inputs.
- GCC 15 host `-std=c11 -O2 -Wall -Wextra -Werror` smoke executable passed strict quorum, 2-2-1 rejection, uint32 extremes, null pointers, and output preservation.
- Xtensa ESP32-S3 GCC `-Os`: candidate object `.text` 103 B, `.data` 0 B, `.bss` 0 B; compiler stack-usage report 64 B for this function. No heap or mutable global storage.
- Clang-cl could not compile host smoke because this environment lacks its MSVC C standard-library headers (`stdio.h` unavailable); do not treat that as a compiler pass. ESP32-target compilation was performed with Xtensa GCC through Arduino CLI.

## Embedded usefulness and alternatives

**Useful when:** a firmware component owns exactly five redundant categorical readings and needs a strict quorum before switching a state, fault label, or mode; fixed-size scan cost and allocation-free operation are attractive in a bounded control loop or diagnostic path.

**Not useful when:** the voter count is variable, weighted, or larger; an existing three-input voter or a small local majority loop covers the use case; timing must be lower than the measured scan, in which case a dedicated majority circuit or tuned network may be preferable; or the signals are numeric estimates requiring median/consensus rather than exact equality. Float arithmetic does not replace categorical equality voting. A majority result alone is not proof that sensors are independent or correct.

## Redundancy analysis and limitations

This is a specialized arity-five companion to `rm_state_majority3_u32`, not a general voter. It adds a useful strict 3-of-5 contract but remains easily composed from a local fixed-size implementation when an application needs this once. Retain as a specialized embedded primitive rather than adding it to the default public surface. Equality is exact over all 32 bits; callers needing tolerances or weighted confidence need a different contract. The 270-cycle no-majority path is the slower observed path because the implementation scans occurrence counts for all candidate values.
