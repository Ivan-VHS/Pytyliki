# DAK Anthem — Hardware Qualification Evidence v1

**Owner:** Pytyliki supplies bounded, read-only hardware discovery and measurement evidence. It does not own mobile kernel code, device drivers, firmware flashing or the DAK compatibility registry.

DAK Anthem is intended for phones, tablets, foldables, rugged handhelds and other mobile form factors. A target becomes supported only when its exact model, board revision, SoC revision, architecture, display/input, storage, radios and power behavior have been qualified on physical hardware.

Pytyliki contributes a reproducible evidence record for the hardware-dependent checks. Each record identifies the measurement tool build, test environment, exact DAK profile ID, result and evidence hashes.

## Required evidence groups

- CPU/architecture: reported ISA, core topology and timer availability; compare with the declared board profile.
- Memory: capacity, memory map and bounded allocation/pressure behavior.
- Display/input: panel mode, orientation, touch/stylus capabilities and input latency sample.
- Storage: controller identity, read-only geometry and bounded benchmark in a disposable test volume only.
- Connectivity: enumerate Wi-Fi/Bluetooth/cellular/GNSS providers without transmitting, pairing or altering modem state.
- Power/thermal: battery and thermal provider presence, sensor availability and bounded sustained-load observations.
- Suspend/resume: observed state transitions and device re-enumeration evidence.

Every measurement records units, method, sample count, tool version and limitations. Hardware values are not normalized into universal rankings. Unknown/unsupported is a valid result and must not become pass. Device serials, IMEI, SIM identifiers, account tokens and personal location are forbidden in committed evidence.

The profile remains unqualified until DAK consumes the record and independently admits the exact model. A green measurement record is not by itself a driver certification.
