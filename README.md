<p align="center"><img src="assets/banner.svg" alt="Regulenta"></p>

# Regulenta

Checked limits, state qualification, hysteresis, and bounded control helpers.

## Capabilities

The library provides independent C functions for the operations represented by its public headers. Functions are intended for deterministic use in embedded and systems code; consult the API reference for exact mathematical definitions, ranges, and failure behavior.

- C99 implementation with caller-owned inputs, outputs, and state
- Separate source translation units for selective integration
- No required operating-system service or dynamic allocation

## Build and test

```sh
cmake -S . -B build -DBUILD_TESTING=ON -DSTRICT_WARNINGS=ON -DCMAKE_BUILD_TYPE=Debug
cmake --build build --config Debug
ctest --test-dir build -C Debug --output-on-failure
```

For direct integration, include the header for each selected operation and compile its corresponding source file. CMake builds a static library and optional host tests.

## Validation status

The repository's host CI workflow is available from the [Actions page](https://github.com/Vanderhell/regulenta/actions). The current product APIs have not yet completed the full independent contract and coverage review. ESP32-S3 API-level validation for the current source revision: **HW NOT VERIFIED**. Per-function cycles and isolated flash, static RAM, and stack measurements: **NOT MEASURED**. See [Testing](docs/TESTING.md), [Audit](docs/AUDIT.md), and [Performance](docs/PERFORMANCE.md) for the evidence and remaining scope.

## Documentation

- [API reference](docs/API_REFERENCE.md)
- [Functional guide](docs/FAMILY_GUIDE.md)
- [Architecture](docs/ARCHITECTURE.md)
- [Testing](docs/TESTING.md)
- [Performance](docs/PERFORMANCE.md)

## License

Apache License 2.0. See [LICENSE](LICENSE) and [NOTICE](NOTICE).
