# ESP32-S3 device test: rm_counter_leaky_u32

## Target and build

- ESP32-S3 dongle revision v0.2, CPU 240 MHz, USB-Serial/JTAG CDC, COM36
- Arduino-ESP32 core 3.3.10; Xtensa GCC 14.2.0; Arduino CLI 1.4.1
- FQBN: `esp32:esp32:esp32s3:USBMode=hwcdc,CDCOnBoot=cdc,UploadSpeed=921600`
- Build and flash: PASS; whole application image 310,936 bytes (23% of 1,310,720 bytes); global RAM 22,192 bytes (6% of 327,680 bytes)
- Whole-sketch measurements include framework, serial support, and test harness.

## Test results

- 10 fixed checks: initial admission, full-bucket rejection, carried fractional leak, exact leak transition, empty and refill behavior, timestamp rollover, ambiguous half-range rejection, null output, and invalid capacity/interval.
- 1,000,000 deterministic timestamped attempts at capacity 17 and interval 37 matched an independent uint64 arithmetic model for every state field and admission result.
- Serial result: `RMDEVICE|rm_counter_leaky_u32|PASS|known=10|longrun=1000000|differential=1000000|checksum=3569089481|cycles_x100=7860|min_x100=7859|max_x100=7860|cpu_mhz=240|final_level=3|final_remainder=20|sink=0`
- Tested state stayed within capacity and oracle-equivalent for the full sequence. The test does not establish behavior for concurrent access or configuration changes during a state's lifetime.

## Timing

Ten 100,000-call runs measured 78.59–78.60 cycles per event (about 328 ns at 240 MHz), including loop and timestamp generation. Runtime-variable interval division is included in the measurement.

## Purpose and category

A bounded leaky-bucket counter drains one unit per configured interval and admits an event when the post-leak occupancy has room. It supports bursts followed by smoothed sustained admission. Category: embedded burst control / event-rate limiting. Appropriate for telemetry, diagnostics, or command ingress that may discard over-limit events. A fixed-window quota costs less when bursts at window boundaries are acceptable; choose a queue with backpressure if event loss is unacceptable.
