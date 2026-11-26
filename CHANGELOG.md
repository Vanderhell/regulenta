# Changelog

All notable changes to Regulenta are recorded here.

## Unreleased

- Namespaced the public C API and headers under `regulenta_` and `include/regulenta/`.
- Added a standalone CMake static-library target, install package, and C/C++ header checks.
- Added direct fixed-seed coverage for the six operations that had lacked direct calls in the product test suite.
- Repaired the missing private backoff helpers so the three affected operations link as a standalone library.
- Preserved the previous headers and oracle snapshots under test-only paths.
