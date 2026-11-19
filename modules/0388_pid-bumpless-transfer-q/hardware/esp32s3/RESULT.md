# ESP32-S3 hardware validation

## Target and build

- ESP32-S3 dongle rev v0.2, 240 MHz, USB-Serial/JTAG on COM36; 8 MiB PSRAM detected.
- Arduino CLI 1.4.1, ESP32 core 3.3.10; FQBN `esp32:esp32:esp32s3:USBMode=hwcdc,CDCOnBoot=cdc,UploadSpeed=921600`.
- Build and flash passed; esptool verified the application image hash.
- Full sketch: 310,352 bytes flash (23% of 1,310,720), 22,184 bytes globals (6% of 327,680), including runtime and harness.

## On-device checks

- PASS exhaustive all 16,777,216 signed 8-bit output/P/D triples, compared with widened int64 arithmetic.
- PASS signed int32 edge and mixed-sign cases.
- PASS positive and negative integral-result overflow and null output; failure leaves the output unchanged.
- PASS 1,000,000 seeded full-width triples with exact reconstruction property `P + I_new + D == output` whenever result is representable.
- PASS 500,000 deterministic full-domain calls repeated with matching rolling hashes.
- Final serial marker: `RMDEVICE|PASS|checks=17777219|million_random=1000000|stable_replay=500000`.

## Speed

- Average 130.66 cycles/call; batch averages 130.65..130.67.
- Ten 100,000-call batches at 240 MHz, including generation of representable P/D/output terms, loop and volatile sink. About 0.544 microseconds/call in this harness.

## Use and category

Category: PID mode transfer / integrator state initialization. Useful when switching a controller into automatic mode or changing control terms and the new integral contribution must preserve the current output exactly. All terms must share the same Q scaling and output units. The caller still needs integral clamps, anti-windup and controller-state policy; this helper only solves one algebraic equation.
