# ESP32-S3 validation: rm_state_majority3_u32

## Result

Validated on the RoundMath ESP32-S3 Dongle v0.2 (ESP32-S3 revision 0.2, 240 MHz), Arduino CLI 1.4.1, and ESP32 Arduino core 3.3.10. Device and host tests passed.

## What it does and category

Given three categorical `uint32_t` state values, returns the repeated value if any pair matches. If all inputs differ, it reports `has_majority=false` and preserves the value output. Category: redundant-source consensus / diagnostic state voting. Stateless, no allocation or global state.

## Device validation

- Individually compared all 512 triples over values 0–7 against the independent Python equality oracle: PASS.
- Individually compared 4,096 seeded full-width triples against the same oracle, including constructed equal-pair cases for each input position, all-equal cases, all-distinct cases, and values around the sign bit and `UINT32_MAX`: PASS.
- The device checked all six input permutations for each seeded case, including the exact result and preservation of the value output when no majority exists: PASS.
- Host C smoke tested both pair positions, all-distinct preservation, null pointers, and full-width endpoints. Candidate pytest additionally checked 5,000 boundary-biased and 100,000 seeded full-width triples. Strict GCC C11 and Clang-cl `/W4 /WX` source builds passed.
- Firmware reported zero failures. Device suite elapsed 8,312,037 us including serial transfer and ACK pacing. Cycle samples: no-majority path 35 cycles; first-pair match 36 cycles (~0.15 us) at 240 MHz.
- Firmware image: 310,740 bytes flash; 22,192 bytes globals; 352,628 bytes free heap reported after tests.

## Timing and footprint

Xtensa ESP GCC 14.2, `-Os`: 52 bytes text, zero data, zero BSS; static stack report 32 bytes. At most three equality comparisons. Reproduced host benchmark: 10 million calls in 0.021 s versus equivalent inline comparisons in 0.023 s; host timing does not predict MCU cycles.

## Build and compiler validation

Arduino build/upload succeeded and esptool verified flashed image hashes. Strict host GCC C11 smoke, candidate pytest, and Clang-cl 22.1 `/W4 /WX` source compilation passed. ASan/UBSan and MSVC were unavailable in the prior research environment; no MCU sanitizer was run.

## Embedded usefulness

Useful when three independent controllers, sensors, replicated state stores, or protocol sources report a categorical mode/fault code and firmware needs explicit consensus or no-consensus handling.

Not useful when values are boolean and an existing debounce/time-window policy is intended, when a numeric median is desired, or when all-distinct states need a custom tie-break. For one local check, an inline equality expression is just as clear; this helper adds value mainly at module boundaries where the no-majority result must be explicit.

## Alternatives and redundancy

`rm_sensor_triple_median_i32` returns the numeric middle value, which differs from categorical majority. `rm_debounce_majority_bool` votes across a time sequence, not three simultaneous categorical sources. No production three-way categorical majority API exists. The function is semantically distinct, though its fixed three-input scope makes it specialized.

## Limitations

Only three values are considered. If all differ, the caller must choose recovery/escalation policy. The function does not weight sources or account for correlated failures.

## Final rationale

All 512 small-domain triples and 4,096 full-width on-device cases matched an independent oracle, including all permutations and output preservation. It is tiny and fast with a clear no-consensus contract, but has a narrow fixed arity; retain as SPECIALIZED outside the default public API.
