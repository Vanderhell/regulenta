# ESP32-S3 device result: `rm_debounce_time_bool`

## Device and build

- ESP32-S3 revision v0.2, CPU 240 MHz; USB serial/JTAG on COM36.
- Arduino-ESP32 3.3.10 / Xtensa GCC 14.2.0; FQBN `esp32:esp32:esp32s3:USBMode=hwcdc,CDCOnBoot=cdc,UploadSpeed=921600`.
- Flash upload completed and esptool verified the image hash.
- Arduino reported sketch usage 310,728 bytes; flashed `.bin` was 310,880 bytes (24% of 1,310,720-byte app partition). Global data 22,192 bytes (6% of 327,680-byte SRAM). Harness/runtime included.

## On-device validation

Serial result: `RMDEVICE|rm_debounce_time_bool|PASS|known=21|longrun=1000000|delay=37|checksum=3819052504|cycles_x100=5129|min_x100=5129|max_x100=5130|cpu_mhz=240|sink=0`.

- Exact first differing sample, preceding tick, and transition tick were tested for delays 1, 2, 5, 255, and `INT32_MAX`, with each timer start near `UINT32_MAX` so the interval crossed wrap.
- Cancellation when the input returns to the stable value passed. A pending interval longer than half the uint32 timer range restarted its timestamp as specified.
- Zero and above-half-range delays, invalid `pending_valid=2`, and null pointer cases were rejected without mutating state or stable output.
- One million seeded updates with irregular increments (0–999 ticks) and fixed 37-tick delay matched an independent model after every call across timer wrap. State and stable value matched every step.

## Timing and embedded assessment

Ten batches of 100,000 samples with 10-tick cadence, 250-tick delay, and alternating 10,000-sample phases measured 51.29 cycles/call (51.29–51.30), about 214 ns at 240 MHz. Work is O(1). This is useful when debounce is specified in elapsed time despite irregular sampling; regular fixed cadence can use the simpler sample counter. A prolonged gap above half the timer range restarts the dwell interval and may delay transition.

## Harness

`esp32s3.ino` links the isolated candidate and uses a separate field-based state model. Seed: `0x524D0183`.