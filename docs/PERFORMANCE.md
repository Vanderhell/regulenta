# Performance measurements

## ESP32-S3 validation build (2026-12-08)

- Target: ESP32-S3 at 240 MHz.
- Toolchain: ESP-IDF 5.5.1, Xtensa GCC 14.2.0.
- Optimization: `-O3`; checks retained in test code.
- Hardware test programs: 43/43 passed.
- Validation application image: 253,024 bytes. This includes ESP-IDF runtime and the test harness; it is not the isolated library footprint.
- Per-operation cycle counts: NOT MEASURED.
- Isolated library flash, static RAM, and stack usage: NOT MEASURED.
- Main task stack configured at 24,576 bytes; this is not a measured usage or a proven bound.

No isolated performance or memory guarantee is inferred from this validation build.
