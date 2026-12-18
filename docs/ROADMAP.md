# OrderMatch milestones

O0 passed both CTest targets in Debug and Release. All later milestones are planned.

| ID | Scope | Acceptance test |
|---|---|---|
| O0 | Single-symbol limit book + crossing | Demo and price/FIFO/partial fill tests |
| O1 | Cancel + ID lookup, market orders | Valid/invalid cancel, partial market fill, market orders never rest |
| O2 | Amend, trade/event log, replay | Deterministic replay; specify amendment priority and ID policy |
| O3 | Robust command parser, book snapshots, randomized invariant tests | Golden replay; compare with slow reference model |
| O4 | Benchmark harness, latency and throughput | Fixed seed mixed workload; p50/p95/p99 and ops/s |
| O5 | Profile and optimize allocations / memory locality | Before-after same workload; correctness regression suite |
| O6 | Stretch: multi-symbol routing or producer queue | Per-symbol determinism and correctness; thread safety tests |
