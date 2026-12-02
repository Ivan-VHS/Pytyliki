## Pytyliki native-evidence packet

**Branch family:** `native/<cpu|memory|abi|probe>/<change>` / `bench/<target>/<workload>` / `workstation/<surface>` / `integration/<contract>`

**Change class:** discovery / ISA-topology / benchmark / native-core / ABI-layout / resource-memory / CLI-report / workstation-UI / Reaper integration  
**Target:** x86-64 / Elbrus / other explicitly named target  
**Execution mode:** observation-only / bounded benchmark / native mechanism

### 1. Engineering outcome
What machine fact, native capability or workstation task becomes observable or verifiable?

### 2. Evidence source and scope
- Detection source/API and target:
- CPU/ISA/OS/ABI profile:
- Inputs, privilege level and permission assumptions:
- Unit, sampling interval, validity and uncertainty:
- Unsupported and unknown cases:

### 3. Native contract
- [ ] C11 ABI layout, version/size, alignment and calling convention are explicit.
- [ ] Ownership, pointer lifetime, bounds and cleanup are explicit.
- [ ] Integer overflow, allocation and time/iteration budgets are bounded.
- [ ] Hardware effects are capability-gated; observation remains read-only by default.
- [ ] Reaper remains the owner of domain policy and orchestration.
- [ ] No host-specific measurement is generalized to another target.

### 4. Measurement record
| Metric | Unit | Target/profile | Method | Samples | Result | Limitations |
|---|---|---|---|---:|---|---|
| | | | | | | |

### 5. Validation
- [ ] CMake configure/build and affected CTest targets.
- [ ] ABI/layout fixtures and consumer compatibility tests.
- [ ] Invalid descriptors, unsupported ISA and missing-data cases.
- [ ] Repeatability and resource-budget tests.
- [ ] CLI/report schema and UI evidence where affected.

Exact commands and CI links:

### 6. Integration and recovery
Related contracts/PRs, pinned revisions, merge order, fallback behavior and recovery:

### 7. Evidence status
Separate measured, inferred, simulated, unavailable and not-assessed. A benchmark is not a hardware certification.
