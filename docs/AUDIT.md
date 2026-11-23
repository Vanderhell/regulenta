# Regulenta Audit register

## Scope and current evidence

- Project scope: Control state, debounce, hysteresis, limits and retry policy.
- Implemented public declarations inventoried from `include/` and matched to `src/`: 37.
- Candidate package assignments: 38; assignments are provisional and do not establish API equivalence.
- Root CTest C sources: 37.
- Direct-call scan: 30 root-test source, 32 preserved module-test source, 5 without a located direct call.
- Overall readiness: imported for review; not release-ready.

## Remaining audit work

- Manually review test assertions, independent references, and boundary/error behavior for every API; a direct-call scan does not prove meaningful coverage.
- Add direct tests for the 5 implemented APIs with no located root or preserved module-test call.
- Add and execute an individually identifiable hardware check for every API before claiming per-primitive ESP32-S3 coverage.
- Measure per-API performance, isolated library flash/RAM, and stack use before making performance or footprint claims.
