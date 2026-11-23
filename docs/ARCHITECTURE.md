# Regulenta Architecture and integration

## Project layout

- `include/`: public C headers.
- `src/`: staged implementation files linked by the static target.
- `modules/`: preserved candidate packages and provenance, including source tests and historical hardware records when present.
- `tests/`: tests registered by the root CMake configuration.
- `catalog/modules.csv`: source-candidate mapping and artifact evidence.

## CMake integration

```cmake
add_subdirectory(path/to/regulenta)
target_link_libraries(your_target PRIVATE regulenta)
```

For selected-file integration, compile the corresponding `src/*.c` file(s) and add `include/` to the include path. Verify all transitive project dependencies and strict C99 compatibility for the selected subset; imported sources may still need dependency review.

No operating-system service is required by the root library target. Check each selected primitive's implementation for allocation and stack requirements before embedded use.
