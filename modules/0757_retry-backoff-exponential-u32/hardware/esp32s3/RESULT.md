# ESP32-S3 device result: rm_retry_backoff_exponential_u32

## Disposition and purpose

`SPECIALIZED`; retained outside the public API. Category: deterministic exponential retry pacing. For zero-based index `i`, initial delay `b`, and maximum `m`, return `min(m, b*2^i)` when `b<=m`. Zero initial delay remains zero. Invalid bounds and null output fail without modifying the output.

## Device and build

ESP32-S3 dongle v0.2 at 240 MHz, COM36. Arduino CLI 1.4.1 / ESP32 core 3.3.10; isolated C implementation. esptool verified the firmware. Image size: 310,524 bytes flash and 22,184 bytes global/static data.

## Device tests

PASS: `RMDEVICE|PASS|checks=633020|exhaustive=32768|random=500000|monotone=100000|replay=50000x2`.

The oracle independently doubles in uint64 and clamps at the maximum, stopping at the cap. Coverage includes all 32,768 tuples in `[0,31]^3`, indices 0/1/30/31/32/33/UINT32_MAX, endpoint and invalid-input preservation cases, 500,000 seeded full-width inputs, 100,000 monotonicity/cap-bound sequences through retry index 32, and 50,000 deterministic inputs replayed twice. This exercised the shift-width boundary without performing invalid shifts.

## Runtime and embedded fit

Varied full-width calls averaged 110.34 cycles (0.460 us) over five 100,000-call runs. The implementation is loop-free, with at most one guarded shift and comparisons; no allocation or state. Firmware used 310,524 bytes flash and 22,184 bytes globals/static.

Useful for deterministic capped exponential retries when jitter is not required. Not useful for synchronized fleets that need randomized jitter, deadline scheduling, or a retry policy chosen dynamically. A local shift/clamp expression is adequate for one fixed use; this policy remains specialized. Floating point is unnecessary.

## Reproduction

Build/upload with FQBN `esp32:esp32:esp32s3:USBMode=hwcdc,CDCOnBoot=cdc,UploadSpeed=921600`; read USB serial at 115200 baud.
