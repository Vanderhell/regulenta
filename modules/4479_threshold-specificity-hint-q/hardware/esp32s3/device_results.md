# ESP32-S3 device results

- Target: ESP32-S3 v0.2 at 240 MHz, Arduino-ESP32 3.3.10, USB Serial/JTAG on COM36. Firmware used the isolated research implementation; this candidate remains outside the public API.
- Compile succeeded: 278,579 bytes flash and 21,436 bytes globals. Upload completed with flash hash verification.
- Three repeats covered 48,447 calls: exhaustive TN/FP in 0..31 for Q0..Q5, invalid zero-denominator/scale/null-output cases, explicit rounding and UINT32_MAX boundaries, plus 30,000 seeded full-width TN/FP pairs.
- Independent Python arbitrary-precision quotient/remainder nearest-even oracle matched every status and result. Invalid calls preserved the signed output sentinel.
- Mean observed cost was 329.890 cycles (~1.3745 us at 240 MHz); maximum observed was 4,933 cycles. The outlier is interrupt/measurement noise; neither value is a WCET guarantee.
