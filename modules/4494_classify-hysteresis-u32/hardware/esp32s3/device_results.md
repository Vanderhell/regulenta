# ESP32-S3 device results

- Target: ESP32-S3 v0.2 at 240 MHz, Arduino-ESP32 3.3.10, USB Serial/JTAG on COM36. Firmware used the isolated hysteresis implementation.
- Compile succeeded: 278,651 bytes flash and 21,436 bytes globals. Upload completed with flash hash verification.
- Tested 110,633 transitions: exhaustive small score/delta combinations, UINT32_MAX and tie boundaries, invalid/null cases, 10,000 seeded full-width transitions, and a 100,000-step deterministic stateful sequence in which each output class became the next current class.
- Independent Python integer transition oracle matched every status and next class. Delta zero still required a strictly greater challenger; ties retained the current class; invalid cases preserved the sentinel.
- Mean observed cost was 129.206 cycles (~0.538 us at 240 MHz); maximum observed was 5,493 cycles, an interrupt/measurement outlier. This is not a WCET bound.
