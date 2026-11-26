# ESP32-S3 device result: `rm_event_refractory_gate_u32`

## Device and build

- ESP32-S3 revision v0.2, CPU 240 MHz; USB serial/JTAG on COM36.
- Arduino-ESP32 3.3.10 / Xtensa GCC 14.2.0; FQBN `esp32:esp32:esp32s3:USBMode=hwcdc,CDCOnBoot=cdc,UploadSpeed=921600`.
- Flash upload completed and esptool verified the image hash.
- Arduino reported sketch usage 310,648 bytes; flashed `.bin` was 310,800 bytes (24% of 1,310,720-byte app partition). Global data 22,192 bytes (6% of 327,680-byte SRAM). Includes harness/runtime.

## On-device validation

Serial result: `RMDEVICE|rm_event_refractory_gate_u32|PASS|known=9|longrun=1000000|accepted=775767|checksum=2658906486|cycles_x100=5242|min_x100=5241|max_x100=5243|cpu_mhz=240|sink=0`.

- Fixed tests verified a false event does not initialize state, first event acceptance, rejection one tick before expiry without moving the timestamp, acceptance exactly at expiry, timer rollover, ambiguous half-range rebase/rejection, zero refractory acceptance, invalid marker, and invalid duration.
- One million seeded mixed event/no-event inputs with irregular 0–999 tick increments matched an independent field-based oracle after every call. 775,767 events were accepted; false event inputs left timestamp and initialization state unchanged.
- Invalid duration/state calls preserved state and accepted-output sentinel.

## Timing and embedded assessment

Ten batches of 100,000 inputs with an event every 100 ticks and refractory duration 250 measured 52.42 cycles/call (52.41–52.43), about 218 ns at 240 MHz. The caller state is one timestamp and an initialization byte. This suits generic notifications or retry/actuator events when dropped repeats are acceptable; it is not a queue, token bucket, or debounce filter. Suppressed events are lost, and caller synchronization is required for concurrent sources.

## Harness

`esp32s3.ino` links the isolated candidate and uses widened modular elapsed arithmetic in a field-based reference model. Seed: `0x524D0197`.