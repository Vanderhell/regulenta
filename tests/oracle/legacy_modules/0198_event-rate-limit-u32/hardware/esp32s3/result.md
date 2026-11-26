# ESP32-S3 device result: `rm_event_rate_limit_u32`

## Device and build

- ESP32-S3 revision v0.2, CPU 240 MHz; USB serial/JTAG on COM36.
- Arduino-ESP32 3.3.10 / Xtensa GCC 14.2.0; FQBN `esp32:esp32:esp32s3:USBMode=hwcdc,CDCOnBoot=cdc,UploadSpeed=921600`.
- Flash upload completed and esptool verified the image hash.
- Arduino reported sketch usage 310,788 bytes; flashed `.bin` was 310,944 bytes (24% of 1,310,720-byte app partition). Global data 22,192 bytes (6% of 327,680-byte SRAM). Includes harness/runtime.

## On-device validation

Serial result: `RMDEVICE|rm_event_rate_limit_u32|PASS|known=8|longrun=1000000|admitted=995345|rejected=4655|checksum=757126585|cycles_x100=6345|min_x100=6344|max_x100=6346|cpu_mhz=240|sink=0`.

- Fixed tests exhausted quota two, confirmed a rejected third attempt preserved both window start and count, reset and admitted exactly at the window boundary, crossed uint32 rollover, and checked `UINT32_MAX` quota/count.
- One million seeded timestamps matched an independent widened modular elapsed model after every attempt. Window was 100 ticks, quota five; timestamps included repeated, ordinary, boundary-adjacent, and half-range jumps.
- Invalid zero/half-range windows, zero quota, malformed initialized state, and null output were rejected with state/output preserved.

## Timing and embedded assessment

Ten batches of 100,000 attempts spaced three ticks apart, window 1,000 and quota ten, measured 63.45 cycles/call (63.44–63.46), about 264 ns at 240 MHz. The caller state is a timestamp, accepted count, and initialized byte. This is useful for bounded diagnostic/notification rates when dropping excess events and boundary bursts are acceptable. It is not a smooth rate limiter: events can burst on either side of the fixed-window edge. Use a token/leaky bucket or queue where smoothing or lossless delivery matters.

## Harness

`esp32s3.ino` links the isolated candidate and uses a uint64 modular-difference reference. Seed: `0x524D0198`.