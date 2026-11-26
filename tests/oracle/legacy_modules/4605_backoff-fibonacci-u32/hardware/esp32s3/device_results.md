# ESP32-S3 device result: rm_backoff_fibonacci_u32

Date: 2026-11-06. Target: ESP32-S3 revision v0.2, Arduino-ESP32 3.3.10, USB Serial/JTAG, 240 MHz.

## Device checks

Compiled/flashed isolated C source. Three repeated passes ran 30,936 cases each (92,808 total): exhaustive retry index 0..60, initial delay 0..16 and all caps from initial through 32; zero/base-equals-cap and UINT32_MAX/index overflow boundaries; and 5,000 seeded full-width tuples per pass. All outputs/statuses matched an independent Python fast-doubling Fibonacci oracle that uses cap-bounded output, not the production two-term recurrence.

The first oracle run found an error in the reference's early cap check (it capped on the next Fibonacci term even when the requested term remained below cap). The reference condition was corrected and the complete device run repeated. Final run passed. Mean 101.815 cycles/call; observed max 5,888 cycles at 240 MHz, not a WCET guarantee.

Firmware: 278,523 bytes flash (21% of 1,310,720-byte application limit), 21,436 bytes globals (6% of 327,680-byte internal RAM limit). Reproduce with `python verify_device.py COM36`.

## Use

Computes a deterministic capped Fibonacci retry delay in O(1) state and at most 46 iterations. Useful only when firmware deliberately chooses Fibonacci retry growth; add caller-managed jitter/deadline policy when desynchronization or bounded overall retry time matters. For ordinary retries, capped exponential or fixed delays are simpler. No floating point is needed.
