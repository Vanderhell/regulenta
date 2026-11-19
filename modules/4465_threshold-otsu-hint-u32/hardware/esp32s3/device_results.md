# ESP32-S3 device results

- Target: ESP32-S3 v0.2 at 240 MHz, Arduino-ESP32 3.3.10, USB Serial/JTAG on COM36. Firmware used the isolated experiment implementation; it was not integrated into the public API.
- Compile succeeded: 279,367 bytes flash and 21,436 bytes globals. Upload completed with flash hash verification.
- Three repeats of 76 deterministic histograms passed (228 calls). Coverage includes empty and single-class rejection, equal/multimodal ties, extreme two-class distributions, all UINT32_MAX bins, dense and sparse seeded full-width histograms, null pointers, and output-alias rejection.
- Independent Python `Fraction` between-class score oracle matched every selected threshold and status. Ties selected the smallest maximizing cut; invalid cases preserved the output sentinel or aliased histogram bin.
- Mean observed cost was 457,759.307 cycles (~1.907 ms at 240 MHz); maximum observed was 834,332 cycles (~3.476 ms). The fixed 256-bin exact multiword score comparison is substantially more expensive than the preceding histogram diagnostics. These observations are not WCET guarantees.
