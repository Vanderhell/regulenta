# ESP32-S3 device validation ? rm_queue_hysteresis_state_u32

- ESP32-S3 QFN56 rev v0.2, Arduino core 3.3.10, 240 MHz, COM36. Build/upload and firmware hash verification passed.
- Sketch footprint: 278,483 B flash (21%), 21,436 B global RAM (6%), including harness/runtime.
- Three deterministic runs ? 40,061 transitions (120,183 total). Directed tests cover enter at `upper`, remain inactive below it, remain active above `lower`, exit at `lower`, full uint32 extremes, equal/reversed thresholds, and invalid-state preservation. Each run then executes a 40,000-transition stateful sequence with state carried forward between transitions and thresholds/occupancy spanning uint32.
- Oracle independently applies the transition definition and preserves the prior latch state on invalid thresholds.

| Run | Transitions | Mismatches | Mean time/call | Max cycles |
|---:|---:|---:|---:|---:|
| 1 | 40,061 | 0 | 0.11245 us | 1,100 |
| 2 | 40,061 | 0 | 0.11174 us | 1,109 |
| 3 | 40,061 | 0 | 0.11208 us | 1,109 |

All 120,183 transitions passed, including 120,000 long-sequence steps, without state divergence. This is useful for uint32 queue high/low watermarks where existing signed-range hysteresis does not cover occupancy. For small queues already within int32, the existing dual-threshold debounce primitive or local conditionals are simpler. It does not add synchronization/atomicity, sampling debounce, or policy for threshold changes. SPECIALIZED remains supported; the test sequence validates latch stability, not concurrent access.
