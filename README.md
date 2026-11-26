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
cmake -S . -B build -DREGULENTA_BUILD_TESTS=ON -DREGULENTA_BUILD_ARCHIVED_TESTS=ON -DREGULENTA_STRICT_WARNINGS=ON -DCMAKE_BUILD_TYPE=Debug
cmake --build build --config Debug
ctest --test-dir build -C Debug --output-on-failure
```

## Quick start

```c
#include <regulenta/debounce_time_bool.h>

int main(void)
{
    regulenta_debounce_time_state state = {0u, 0u, false};
    bool stable = false;

    if (!regulenta_debounce_time_bool(&state, 100u, 10u, true, &stable)) return 1;
    if (!regulenta_debounce_time_bool(&state, 110u, 10u, true, &stable)) return 1;
    return stable ? 0 : 1;
}
```

This example is available as [`examples/basic_debounce.c`](examples/basic_debounce.c).

For an installed package, link the exported target:

```cmake
find_package(Regulenta CONFIG REQUIRED)
target_link_libraries(application PRIVATE Regulenta::Regulenta)
```

For source-tree integration, use `add_subdirectory(path/to/regulenta)` and link `Regulenta::Regulenta`. For selective integration, include only the operation's public header and compile its matching `src/<operation>.c` file, for example `cc -std=c99 -Iinclude example.c src/debounce_time_bool.c -o example`. CMake builds a static library; host tests and examples are opt-in.

## Validation status

The repository's host CI workflow is available from the [Actions page](https://github.com/Vanderhell/regulenta/actions). The current product APIs have not yet completed the full independent contract and coverage review. ESP32-S3 API-level validation for the current source revision: **HW NOT VERIFIED**. Per-function cycles and isolated flash, static RAM, and stack measurements: **NOT MEASURED**. See [Testing](docs/TESTING.md), [Audit](docs/AUDIT.md), and [Performance](docs/PERFORMANCE.md) for the evidence and remaining scope.

## Documentation

- [API reference](docs/API_REFERENCE.md)
- [Functional guide](docs/FAMILY_GUIDE.md)
- [Architecture](docs/ARCHITECTURE.md)
- [Testing](docs/TESTING.md)
- [Performance](docs/PERFORMANCE.md)
- [Changelog](CHANGELOG.md)
- [Contributing](CONTRIBUTING.md)
- [Security policy](SECURITY.md)

## License

Apache License 2.0. See [LICENSE](LICENSE) and [NOTICE](NOTICE).
