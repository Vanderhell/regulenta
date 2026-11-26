# Regulenta architecture

## Product structure

- `include/regulenta/` contains the self-contained public C99 headers.
- `src/` contains one production translation unit per public operation; `src/internal/` contains private, header-only support used within this standalone library.
- `tests/` contains direct product tests. `tests/oracle/legacy_modules/` holds preserved upstream test and source snapshots for optional historical oracle execution; it is not part of the production target.
- `tests/legacy_include_migration/` is test-only compatibility input. The original 111 public and internal header files were compared byte-for-byte with the repository's pre-migration Git tree.

The installed target is `Regulenta::Regulenta`; the build-tree alias is the same. CMake lists production translation units explicitly. Tests, archived oracle tests and examples are opt-in.

## CMake use

```cmake
find_package(Regulenta CONFIG REQUIRED)
target_link_libraries(application PRIVATE Regulenta::Regulenta)
```

Or embed the source repository:

```cmake
add_subdirectory(path/to/regulenta)
target_link_libraries(application PRIVATE Regulenta::Regulenta)
```

For selective source integration, include only required `<regulenta/...>` headers, compile matching `src/<operation>.c` files and add `include/` to the include path. Operations are separate translation units. Backoff operations that use private helpers include those helpers statically from `src/internal/backoff_helpers.h`; no separate support object is needed.

The target has no required OS, heap, thread or third-party library dependency. State is caller-owned. Individual operations have their own state and numeric preconditions; check each API entry before selecting it for a constrained target.
