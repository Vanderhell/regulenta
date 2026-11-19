# ESP32-S3 hardware validation

## Target and build

- ESP32-S3 dongle rev v0.2, 240 MHz, USB-Serial/JTAG on COM36; 8 MiB PSRAM detected.
- Arduino CLI 1.4.1, ESP32 core 3.3.10; FQBN `esp32:esp32:esp32s3:USBMode=hwcdc,CDCOnBoot=cdc,UploadSpeed=921600`.
- Build and flash passed; esptool verified the final application hash.
- Full test sketch: 310,684 bytes flash (23% of 1,310,720), 22,184 bytes globals (6% of 327,680), including Arduino runtime and harness.

## On-device checks

- PASS 1,149,984 exhaustive bounded cases: all measurement, prior measurement and gain values in [-16,16], elapsed ticks 1..32.
- PASS zero elapsed and null output rejection; positive/negative output overflow cases leave output unchanged.
- PASS explicit signed nearest-even ties: −0.5→0, −1.5→−2, +0.5→0, +1.5→+2.
- PASS INT32 endpoint differences and INT32_MIN gain cases.
- PASS 1,000,000 seeded full-width measurements/gains/timer intervals against an exact signed rational quotient/remainder reference, including unrepresentable outputs. Host `Fraction` oracle independently covers the mathematical contract.
- PASS 500,000 constant-memory deterministic replay conversions with matching hashes.
- Final serial marker: `RMDEVICE|PASS|checks=2149986|million_random=1000000|stable_replay=500000`.

## Speed

- For Q16 gain 1.0, 1,000 timer ticks and measurement changes within ±500: average 293.82 cycles/call; batch averages 293.81..293.83.
- Ten batches of 100,000 calls at 240 MHz. Includes bounded input generation, 64-bit product/division, loop and volatile sink. About 1.224 microseconds/call in this harness. ISR suitability depends on encoder edge rate and timer policy.

## Use and category

Category: PID derivative-on-measurement / fixed-point control. Useful when a PID controller derives its D term from sensor change to avoid setpoint derivative kick. The measurement and gain units must match, elapsed ticks must be nonzero and consistently scaled, and the caller handles filtering/noise. A full PID controller or a prefiltered derivative state may be more appropriate when derivative noise or controller-state management dominates.
