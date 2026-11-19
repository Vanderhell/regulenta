# ESP32-S3 device result: `rm_debounce_majority_bool`

## Device and build

- ESP32-S3 revision v0.2, CPU 240 MHz; USB serial/JTAG on COM36.
- Arduino-ESP32 3.3.10 / Xtensa GCC 14.2.0; FQBN `esp32:esp32:esp32s3:USBMode=hwcdc,CDCOnBoot=cdc,UploadSpeed=921600`.
- Flash upload completed and esptool verified the image hash.
- Arduino reported sketch usage 311,028 bytes; flashed `.bin` was 311,184 bytes (24% of 1,310,720-byte app partition). Global data 22,192 bytes (6% of 327,680-byte SRAM). Includes harness/runtime, not isolated primitive footprint.

## On-device validation

Serial result: `RMDEVICE|rm_debounce_majority_bool|PASS|known=8|exhaustive=682|longrun=200000|window=17|checksum=791387020|cycles_x100=13245|min_x100=13245|max_x100=13246|cpu_mhz=240|sink=0`.

- All 682 full input patterns for odd windows 1, 3, 5, 7, and 9 were tested through startup and full-window transition. The result was checked against direct sample-pattern majority.
- A separate boolean ring-buffer/deque oracle checked 200,000 seeded random samples with window 17; history, valid count, readiness, and stable value matched on every update.
- Invalid windows 0, 2, and 32, invalid history bits, valid count above window, and null pointers were rejected without changing state/output. Maximum supported window 31 is covered by host tests; the implementation masks below bit 31 and does not shift by 32.

## Timing and embedded assessment

Ten batches of 100,000 inputs with a 600-high/400-low pattern and window 9 measured 132.45 cycles/update (132.45–132.46), about 552 ns at 240 MHz. Cost includes validation and up to nine bit-count operations. This suits sampled switches/digital sensors where scattered outliers should be tolerated; strict consecutive samples use the lower-state counter debounce primitive. A larger window increases worst-case popcount work up to 31 bits, and debounce time depends on sampling cadence.

## Harness

`esp32s3.ino` links the isolated candidate C implementation; deterministic PRNG seed `0x524D0182`. One initial run exposed an invalid test expectation (a full buffer is valid); the corrected invalid-state vector checks `valid > window`, and the complete rerun passed.