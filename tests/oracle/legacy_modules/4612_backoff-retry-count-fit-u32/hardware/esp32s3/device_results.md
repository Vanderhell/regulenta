# ESP32-S3 device result: rm_backoff_retry_count_fit_u32

Date: 2026-11-06. Target: ESP32-S3 revision v0.2, Arduino-ESP32 3.3.10, USB Serial/JTAG, CPU fixed at 240 MHz. Firmware links the candidate with production capped-backoff and checked-shift helpers.

## Device checks

Compiled/flashed and processed 44,865 vectors: exhaustive base 0..8, cap 0..16, budget 0..64; zero budget/invalid base or cap/null output; exact UINT32_MAX budget/count boundaries; and 15,000 seeded full-width tuples. Python arbitrary-precision oracle calculated the maximal count, fast-forwarding once the interval reaches cap. Two order-sensitive 64-bit hashes over every device status/output matched the independently computed host results.

Mean 175.685 cycles/call; observed max 4,794 cycles at 240 MHz, not a WCET guarantee. Firmware: 279,087 bytes flash (21% of 1,310,720-byte application limit), 21,436 bytes globals (6% of 327,680-byte internal RAM limit). Reproduce with `python verify_device.py COM36`.

## Use

Finds the maximum number of complete capped binary-backoff intervals that fit a uint32 retry budget. Useful for preflight admission against RTOS deadlines, watchdog windows, and radio recovery budgets. The calculated count is maximal for the modeled fixed schedule; jitter and per-attempt processing time are outside the contract. Use the forward total helper when the count is already known.
