# Rift Warden timing evidence — Pytyliki

Pytyliki contributes a read-only frame-budget and measurement-evidence contract. The game targets a 60 Hz fixed tick, bounded catch-up work and an explicit maximum elapsed-time clamp.

A receipt marked not-measured must contain zero sample and timing values. A measured receipt requires at least 1,000 samples and an explicit host-measurement source. No CPU affinity, power governor, driver, device state or kernel scheduling mechanism is changed by this Reaper policy. No physical timing result is claimed.