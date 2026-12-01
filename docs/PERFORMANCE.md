# Regulenta performance and memory

## Current revision

- ESP32-S3 API-level validation: **HW NOT VERIFIED**.
- Per-operation CPU cycles and median/minimum/maximum time: **NOT MEASURED**.
- Isolated library flash contribution: **NOT MEASURED**.
- Isolated static RAM contribution: **NOT MEASURED**.
- Stack usage: **NOT MEASURED**.

## Historical measurement context

A previous whole-firmware measurement reported 337,824 bytes of image size and 22,184 bytes of static RAM. These values include the runtime and test harness and are not isolated Regulenta library measurements. They do not establish complete API-level hardware coverage.

No performance or memory guarantee is inferred from these records. See [Testing](TESTING.md) for current validation status.
