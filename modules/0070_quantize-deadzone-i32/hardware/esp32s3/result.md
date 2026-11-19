# ESP32-S3 device result: `rm_quantize_deadzone_i32`

## Outcome

PASS on the ESP32-S3 dongle connected as COM36. Category: control input conditioning, deadband and signed quantization.

## What it does

The contract used here maps `|value| <= deadzone` to zero. Outside the closed deadzone, it quantizes the magnitude remaining beyond the edge to the nearest `step`, ties to an even grid index, adds the deadzone back, then restores the sign. Invalid arguments or a result outside `int32_t` return false and leave the output untouched.

Useful for suppressing small sensor noise, motor-control deadband, and quantized joystick or actuator commands. Not useful when quantization levels should be anchored at zero, when the deadzone should be open, or when a stateful noise filter is required. Because the backlog name does not define the anchoring policy, this remains `SPECIALIZED` and isolated.

## Device and build

- Board: ESP32-S3, 240 MHz, USB-Serial/JTAG
- Arduino ESP32 core: 3.3.10
- Compiler: Xtensa GCC 14.2.0
- FQBN: `esp32:esp32:esp32s3:USBMode=hwcdc,CDCOnBoot=cdc,UploadSpeed=921600`
- Sketch footprint: 310,652 bytes flash and 22,192 bytes global RAM, including Arduino runtime and test harness.

## Verification

- Boundary and invalid argument checks include `INT32_MIN`, `INT32_MAX`, zero, deadzone edges, signed values, and nonpositive step.
- Exhaustive differential checks: 16,384 combinations (`value=-64..63`, `deadzone=0..15`, `step=1..8`).
- One million seeded full-width value/deadzone/step triples, seed `0x524D0070`.
- Oracle compares the exact distances to adjacent grid indices using widened integer arithmetic; midpoint ties choose the even index. Output preservation is checked for failures.
- All checks passed. Stress checksum: `4116045727`.

## Target timing

25 batches of 10,000 primitive calls at 240 MHz, with `value=123456789`, `deadzone=1000`, `step=256`:

- Mean: 29,943 cycles per 100 calls = 299.43 cycles/call
- Minimum: 29,938 cycles per 100 calls = 299.38 cycles/call
- Maximum: 29,956 cycles per 100 calls = 299.56 cycles/call
- One-million-case differential/stability run: 627,561,463 cycles; this includes oracle and checks.

The routine uses integer division/remainder; the target timing is significant for high-rate control loops and should be compared against a simpler deadband or zero-anchored quantizer if either meets the requirement. The binary footprint is for the full sketch, not a production-only link.

## Raw device output

```text
RMDEVICE|rm_quantize_deadzone_i32|PASS|stress=1000000|exhaustive=16384|checksum=4116045727|stress_cycles=627561463|batch=10000|min_cycles_x100=29938|mean_cycles_x100=29943|max_cycles_x100=29956|cpu_mhz=240
```
