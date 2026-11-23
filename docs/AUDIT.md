# Regulenta Audit register

## Scope and current evidence

- Project scope: Control state, debounce, hysteresis, limits and retry policy.
- Implemented public declarations inventoried from `include/` and matched to `src/`: 37.
- Candidate package assignments: 38; assignments are provisional and do not establish API equivalence.
- Root CTest C sources: 37.
- Direct-call scan: 30 root-test source, 32 preserved module-test source, 5 without a located direct call.
- Overall readiness: imported for review; not release-ready.

## Remaining audit work

- Independently review every implementation and the complete API contract; this inventory is not a correctness proof.
- Add and enable direct deterministic, boundary, failure-contract, and independent-reference tests for missing or weakly tested APIs.
- Complete build and execution of all preserved module tests; direct-call scans alone do not prove passing behavior.
- Add an individually identifiable hardware check for each API before claiming per-primitive hardware coverage.
- Run the full sanitizer/toolchain matrix on the exact final source revision and collect isolated performance/memory measurements before release.
