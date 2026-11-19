# ESP32-S3 validation: rm_weighted_choice_threshold_u32

## Result

Validated on the RoundMath ESP32-S3 Dongle v0.2 (ESP32-S3 revision 0.2, 240 MHz), Arduino CLI 1.4.1 and ESP32 Arduino core 3.3.10. Device and host tests passed.

## What it does and category

Given 1–32 nonnegative `uint32_t` weights with a positive total fitting `uint32_t`, selects the bucket containing caller-provided integer threshold `t` in `[0,total)`. It returns the first index for which `t < cumulative_weight`; zero-width buckets are skipped. Category: deterministic weighted choice / categorical sampling. RNG and threshold generation remain caller-owned.

## Device validation

- Exhaustively tested all 1,878 valid thresholds across every nonzero weight vector of lengths 1–4 with entries 0–3. Every returned index was compared individually with an independent Python integer cumulative-sum oracle: PASS.
- Tested 512 seeded vectors of lengths 1–32 using full-width weights constrained so their total fits `uint32_t`; each threshold/index pair matched the independent oracle. One vector used a single `UINT32_MAX` weight: PASS.
- Boundary tests covered zero-weight buckets, every cumulative transition in the exhaustive set, count 1/32, all-zero weights, overflow (`UINT32_MAX+1`), threshold equal to total, null pointers, invalid counts, and output preservation: PASS.
- Existing pytest independently exercised the same exhaustive threshold combinations and 20,000 seeded vectors. Strict GCC C11 smoke passed. Firmware reported zero failures.
- Device suite took 2,123,053 us including serial output. Cycle samples for count 32: threshold zero took 303 cycles (~1.26 us); last threshold took 708 cycles (~2.95 us) at 240 MHz.
- Firmware image: 310,568 bytes flash; 22,184 bytes globals; 352,636 bytes free heap reported after tests.

## Timing and footprint

Xtensa ESP GCC 14.2, `-Os`: 108 bytes text, zero data, zero BSS; static stack report 32 bytes. Work is two bounded scans of at most 32 elements, with constant auxiliary memory. Reproduced host benchmark: 10 million count-32 choices in 0.275 s; host throughput does not predict MCU timing.

## Build and compiler validation

Arduino build/upload succeeded and esptool verified the flashed image hashes. Strict host GCC C11 smoke, candidate pytest, and Clang-cl 22.1 `/W4 /WX` source compile passed. ASan/UBSan and MSVC were unavailable in the prior research environment; no MCU sanitizer was run.

## Embedded usefulness

Useful when firmware has dynamic nonnegative weights and a caller-owned PRNG supplies an unbiased threshold. This cleanly separates RNG state from deterministic table selection for channel arbitration, retry-policy selection, or sensor fusion choices. Zero-weight options are naturally unreachable.

Not useful when weights are fixed and a precomputed cumulative table is simpler, when the total exceeds `uint32_t`, when there are more than 32 alternatives, or when constant-time selection is required. Direct priority selection is simpler for deterministic policy. For one selection from raw weights, normalizing them first is unnecessary.

## Alternatives and redundancy

A cumulative scan is the direct local alternative and has the same semantics. Candidate `rm_weight_normalize_q` creates exact-sum Q16.16 probabilities for consumers that need a reusable probability table; this function avoids normalization and works directly with raw weights. The contracts are related but not redundant.

## Limitations

Count is capped at 32 and total at `UINT32_MAX`; timing depends on the selected threshold because the scan exits at the chosen bucket. The function does not generate randomness and is not constant-time.

## Final rationale

All small-domain threshold boundaries and 512 full-width device vectors individually matched the independent integer oracle. The implementation is tiny, fast, deterministic, and distinct from probability normalization, but is a specialized weighted-selection helper; retain outside the default public API pending the project's API policy.
