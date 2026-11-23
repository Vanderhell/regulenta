<p align="center"><img src="assets/banner.svg" alt="Regulenta — Control state, debounce, hysteresis, limits and retry policy"></p>

# Regulenta

**Control state, debounce, hysteresis, limits and retry policy.**

> **Status: imported for review; not release-ready.** Candidate assignment and current verification are provisional; see [Audit](docs/AUDIT.md).

## At a glance

- Public callable names inventoried: **37** ([API reference](docs/API_REFERENCE.md)).
- Candidate packages: **38** (`catalog/modules.csv`). Candidate count is not public API count.
- Root CTest source files: **37**; direct-call inventory **30 root / 32 module-test / 5 not located**.
- C99 static library with public headers under `include/`.
- License: Apache-2.0; copyright notice: Vanderhell.

## Build and test

```sh
cmake -S . -B build -DBUILD_TESTING=ON -DSTRICT_WARNINGS=ON -DCMAKE_BUILD_TYPE=Debug
cmake --build build --config Debug
ctest --test-dir build -C Debug --output-on-failure
```

See [API reference](docs/API_REFERENCE.md), [Testing](docs/TESTING.md), [Family guide](docs/FAMILY_GUIDE.md), [Architecture and integration](docs/ARCHITECTURE.md), [Performance](docs/PERFORMANCE.md), and [Audit](docs/AUDIT.md).

## Embedded validation

Historical COM36 ESP32-S3 project-suite marker `REGULENTA_ALL31_PASS` covered 31 compiled root test programs on 2026-11-19. This is historical suite evidence, not current hardware verification and not individual hardware evidence for every API. Current status: **HW NOT VERIFIED** (COM36 was not present in the 2026-11-23 inventory). Per-API cycles and isolated library flash/RAM/stack measurements are **NOT MEASURED**.

## Suggested repository topics

`c99`, `embedded`, `no-os`, `primitivecore`, `vanderhell`, `regulenta`

## License

Apache License 2.0; see [LICENSE](LICENSE) and [NOTICE](NOTICE).
