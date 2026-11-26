# Contributing

Keep changes focused on the existing control, qualification and bounded-feedback operations. Preserve the public C99 contracts and add a regression test for every confirmed defect.

## Local checks

Configure the library's opt-in strict test build and run CTest in both Debug and Release:

```sh
cmake -S . -B build -DREGULENTA_BUILD_TESTS=ON -DREGULENTA_BUILD_ARCHIVED_TESTS=ON -DREGULENTA_STRICT_WARNINGS=ON -DCMAKE_BUILD_TYPE=Debug
cmake --build build --config Debug
ctest --test-dir build -C Debug --output-on-failure
```

Use a separate build directory for Release. Tests must remain active when `NDEBUG` is defined. Keep production code C99, deterministic and free of required OS, heap or third-party dependencies. Document the actual test and hardware evidence; do not infer coverage from a symbol-name scan alone.
