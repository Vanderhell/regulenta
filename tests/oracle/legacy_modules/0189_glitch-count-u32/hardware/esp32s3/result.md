# ESP32-S3 device result: `rm_glitch_count_u32`

## Device and build

- ESP32-S3 revision v0.2, CPU 240 MHz; USB serial/JTAG on COM36.
- Arduino-ESP32 3.3.10 / Xtensa GCC 14.2.0; FQBN `esp32:esp32:esp32s3:USBMode=hwcdc,CDCOnBoot=cdc,UploadSpeed=921600`.
- Flash upload completed and esptool verified the image hash.
- Arduino reported sketch usage 310,168 bytes; flashed `.bin` was 310,320 bytes (24% of 1,310,720-byte app partition). Global data 22,192 bytes (6% of 327,680-byte SRAM). Harness/runtime included.

## On-device validation

Serial result: `RMDEVICE|rm_glitch_count_u32|PASS|known=5|longrun=1000000|events=10188|count=1062585632|checksum=10188|cycles_x100=4329|min_x100=4329|max_x100=4329|cpu_mhz=240|sink=0`.

- One million seeded events at a 1/97 glitch rate matched an independent saturating-increment model after every update (10,188 classified events).
- Fixed tests covered no event, first increment, `UINT32_MAX-1` to saturation, repeated saturation at `UINT32_MAX`, and null pointer with state preserved.
- The candidate only counts an externally classified event; it does not detect glitches or preserve an event log.

## Timing and embedded assessment

Ten batches of 100,000 checks with an event every 97 samples measured 43.29 cycles/call (43.29–43.29), about 180 ns at 240 MHz. The state is one uint32 and no allocation is used. It can be useful for a saturating lifetime diagnostic count when classification already exists, but an inline guarded increment may be more appropriate in a local hot path. Concurrent updates require caller synchronization or atomics.

## Harness

`esp32s3.ino` links the isolated candidate C implementation and uses deterministic seed `0x524D0189`.