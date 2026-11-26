# Regulenta performance and memory

## Current revision

- ESP32-S3 API-level validation: **HW NOT VERIFIED**.
- Per-operation CPU cycles and median/minimum/maximum time: **NOT MEASURED**.
- Isolated library flash contribution: **NOT MEASURED**.
- Isolated static RAM contribution: **NOT MEASURED**.
- Stack usage: **NOT MEASURED**.

## Historical measurement context

A previous test-firmware record reported 337,824 bytes for the complete test firmware and 22,184 bytes of static RAM under a `WHOLE_SKETCH` scope. Those values include harness/runtime content, predate the current API migration, and are not isolated Regulenta library measurements. The older 31-program marker is also project-suite evidence, not complete API-level evidence.

No performance or memory guarantee is inferred from these records. See [Testing](TESTING.md) for current validation status.
