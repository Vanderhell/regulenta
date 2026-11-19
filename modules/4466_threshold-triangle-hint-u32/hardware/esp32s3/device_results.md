# ESP32-S3 device results

- Target: ESP32-S3 v0.2 at 240 MHz, Arduino-ESP32 3.3.10, USB Serial/JTAG on COM36. Firmware used the isolated Triangle-threshold experiment, not the public API.
- Compile succeeded: 278,823 bytes flash and 21,436 bytes globals. Upload completed with flash hash verification.
- Three repeats of 189 deterministic histograms passed (567 calls). Cases cover left/right longer-tail selection, equal-span tie behavior, single/flat/empty histograms, extreme UINT32_MAX counts, seeded sparse and dense full-width histograms, null pointers, and output aliasing.
- Independent Python `Fraction` line-distance oracle matched every threshold and status. Failure preserved the output sentinel or aliased histogram bin.
- Mean observed cost was 8,617.298 cycles (~35.905 us at 240 MHz); maximum observed was 19,099 cycles. This is not a WCET bound.
