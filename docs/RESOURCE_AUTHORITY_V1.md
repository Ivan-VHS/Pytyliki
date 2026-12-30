# Pytyliki bounded resource authority v1

**Status:** native C11 policy validator with regression tests.

A lease binds a resource-region identifier to a resource-model generation, a subrange, a permission subset, an exclusive expiry tick and a finite operation quota. The API checks each proposed range and consumes one operation only after every check succeeds. Failure leaves the lease unchanged.

The validator first requires a structurally valid resource snapshot using the existing hardware-resource validator. It then checks generation, region existence, region permission compatibility, checked subrange containment, expiration and quota. The lease is caller-owned; concurrent use requires caller synchronization.

This module is an authorization contract only. It does not map MMIO, read/write registers, program DMA, access physical memory, enumerate devices or grant an operating-system capability. Platform execution still belongs behind DAK and a target-specific driver with its own capability boundary.

Limits and dependencies:
- lease format version: 1;
- permission vocabulary: existing READ, WRITE and EXECUTE resource bits;
- generation: must equal the resource snapshot generation;
- expiry: exclusive (the lease is expired when now_ticks is greater than or equal to expires_at);
- quota: one operation per successful validation;
- no heap allocation and no I/O.

CMake test: typed-resource-authority-leases
