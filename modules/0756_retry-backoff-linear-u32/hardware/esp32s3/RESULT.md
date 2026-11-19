# ESP32-S3 device result: rm_retry_backoff_linear_u32

## Disposition and purpose

`SPECIALIZED`; retained outside the public API. Category: deterministic retry pacing. For zero-based retry index `i`, initial delay `b`, increment `s`, and cap `m`, returns `min(m, b+i*s)` when `b<=m`; invalid bounds and null output are rejected without modifying output.

## Device and build

ESP32-S3 dongle revision v0.2 at 240 MHz, COM36. Arduino CLI 1.4.1 / ESP32 core 3.3.10 built the isolated C implementation; esptool verified firmware. Image: 310,544 bytes flash; 22,184 bytes global/static data.

## Device tests

PASS: `RMDEVICE|PASS|checks=665566|exhaustive=65536|random=500000|schedule_properties=100000|replay=50000x2`.

A uint64 oracle evaluated the exact affine delay and cap. Tests covered every tuple in `[0,15]^4`, full-width cap/initial transition cases, zero increment, invalid initial-above-maximum and null-output preservation, 500,000 seeded full-width valid tuples, 100,000 schedule property sequences (base, next retry, and largest retry index), and a deterministic 50,000-case replay twice. Results remained within `[initial, maximum]` and were monotonic in the tested retry-index sequence.

## Runtime and embedded fit

Mixed full-width valid calls averaged 120.52 cycles (0.502 us) across five 100,000-call runs. Work is constant-time: checked multiplication threshold using division, then at most one multiplication/addition. The helper has no allocation or persistent state. Firmware used 310,544 bytes flash and 22,184 bytes globals/static.

Useful for predictable linear retry spacing with a hard tick cap. Not useful when retry jitter, exponential growth, deadlines, or adaptive policy is required. Fixed local schedules can use a direct expression. Floating point is unnecessary.

## Reproduction

Build/upload with FQBN `esp32:esp32:esp32s3:USBMode=hwcdc,CDCOnBoot=cdc,UploadSpeed=921600`; read USB serial at 115200 baud.
