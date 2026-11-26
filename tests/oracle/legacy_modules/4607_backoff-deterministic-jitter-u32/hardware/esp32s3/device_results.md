# ESP32-S3 device result: rm_backoff_deterministic_jitter_u32

Date: 2026-11-06. Target: ESP32-S3 revision v0.2, Arduino-ESP32 3.3.10, USB Serial/JTAG, CPU fixed at 240 MHz. The firmware links the candidate with the production SplitMix32, capped-backoff and checked-shift helpers.

## Device checks

Compiled/flashed and tested 48,393 cases in one device session. Coverage: exhaustive retry 0..39, base 0..8 and cap 0..16; zero base/cap, cap transitions, retry 31/32/UINT32_MAX, uint32 endpoints and null output; plus 30,000 seeded full-width cases. Host Python independently applied exact 32-bit modular SplitMix32 and multiply-high semantics per vector. ESP32 returned two independent order-sensitive 64-bit digests over every status/output; both matched the per-case host oracle digest. No mismatch.

The oracle caps before shifting: for retry>=32 or base>=cap, the bound is already cap. This avoids constructing irrelevant huge Python integers while preserving the exact mathematical capped bound. Mean 121.432 cycles/call; observed maximum 4,307 cycles at 240 MHz (not a WCET guarantee).

Firmware build: 279,123 bytes flash (21% of 1,310,720-byte application limit), 21,436 bytes globals (6% of 327,680-byte internal RAM limit). Reproduce with `python verify_device.py COM36`.

## Embedded use

Deterministic replayable full-jitter retry delay with a caller-owned unique stable seed. Useful for seeded reproducible network/radio/storage retry schedules. Same seeds synchronize clients; SplitMix32 is not cryptographic; multiply-high mapping is near-uniform rather than exactly uniform. Use entropy-backed randomness for nondeterministic retry fleets and rejection sampling if exact uniformity is required.
