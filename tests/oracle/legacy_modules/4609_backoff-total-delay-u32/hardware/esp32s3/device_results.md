# ESP32-S3 device result: rm_backoff_total_delay_u32

Date: 2026-11-06. Target: ESP32-S3 revision v0.2, Arduino-ESP32 3.3.10, USB Serial/JTAG, 240 MHz. Firmware links the candidate and production capped-backoff/checked-shift dependencies.

## Device checks

Compiled/flashed and processed 30,177 cases: exhaustive base 0..8, attempt count 0..32 and cap 0..16; zero/null cases, exact overflow, cap/base boundaries, UINT32_MAX counts, and 15,000 seeded full-width tuples. Host Python independently summed the mathematical intervals using arbitrary-precision integers and a bounded repeated-cap shortcut. Two order-sensitive 64-bit hashes over all per-case statuses/results matched the device; no mismatches.

Mean 186.986 cycles/call; observed max 4,786 cycles at 240 MHz (not a WCET guarantee). Firmware: 279,087 bytes flash (21% of 1,310,720-byte application limit), 21,436 bytes globals (6% of 327,680-byte internal RAM limit). Reproduce with `python verify_device.py COM36`.

## Use

Preflights whether the first N capped binary-exponential retry delays fit a uint32 budget/deadline. Useful for connection recovery, radio retry, watchdog, or RTOS deadline planning. The contract rejects overflow rather than saturating. It excludes jitter, processing time, and variable schedule policy; direct summation is simpler when the retry count is small.
