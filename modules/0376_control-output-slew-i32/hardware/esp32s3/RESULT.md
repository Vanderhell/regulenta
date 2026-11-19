# ESP32-S3 hardware validation

## Target and build

- ESP32-S3 dongle rev v0.2, 240 MHz, USB-Serial/JTAG on COM36; 8 MiB PSRAM detected.
- Arduino CLI 1.4.1, ESP32 core 3.3.10; FQBN `esp32:esp32:esp32s3:USBMode=hwcdc,CDCOnBoot=cdc,UploadSpeed=921600`.
- Build and flash passed; esptool verified the image hash.
- Full sketch: 310,308 bytes flash (23% of 1,310,720), 22,184 bytes globals (6% of 327,680), including runtime and harness.

## On-device checks

- PASS all 16,777,216 signed 8-bit current/target × unsigned 8-bit step combinations against a widened signed-64-bit reference.
- PASS signed INT32_MIN/MAX cross-range, zero and UINT32_MAX step, exact approach and one-short full-width boundaries.
- PASS 1,000,000 seeded full-width current/target/step triples and bounded/no-overshoot property.
- PASS 2,000,000 stateful endpoint-to-endpoint updates (1,000,000 toward INT32_MAX, then 1,000,000 back to INT32_MIN), remaining monotone and in range.
- PASS 500,000 constant-memory deterministic replay calls with matching hashes.
- Final serial marker: `RMDEVICE|PASS|checks=17777223|million_random=1000000|longrun=2000000|stable_replay=500000`.

## Speed

- Average 100.42 cycles/call; batch averages 100.40..100.43.
- Ten 100,000-call batches at 240 MHz with full-domain argument generation, loop and sink. About 0.418 microseconds/call in this harness. Caller scheduling, range clamp and physical actuator response are not included.

## Use and category

Category: control output slew limiting. Useful when a caller-scheduled controller must bound each signed output change while traversing the entire int32 range safely. For an actual output, compose with range clamp as required, then convert/write DAC or PWM. The function has no hidden state: caller retains current output and selects max step consistent with update period and actuator units.
