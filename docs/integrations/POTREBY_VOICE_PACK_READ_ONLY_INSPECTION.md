# Potreby voice-pack inspection profile

This workstream gives Pytyliki a bounded, read-only inspection target for the optional Potreby voice resource pack. It is an inspection profile, not a decoder, playback path or device-modifying operation.

## Inspection contract

- Treat the ZIP and every member as untrusted input.
- Reject absolute paths, parent traversal, symlinks, duplicate normalized paths and unexpected file types.
- Read the manifest as data only; never execute hooks, scripts or embedded commands.
- Check the expected 48 kHz / two-channel OGG metadata, profile directories and the manifest's declared clip count.
- Record the archive SHA-256 and each member's SHA-256 before reporting a pack as reviewed.
- Keep extraction and playback outside the inspection process.

The Potreby pack contains two phrase banks (lines/male and lines/female) with 67 OGG clips per bank. “Male” and “female” are names of the selected lower and higher pitch presets; Pytyliki must not infer speaker identity from a filename.

## Output record

An inspection receipt should include archive hash, normalized member list, total unpacked bytes, clip counts by bank, sample rate, channel count, left/right difference measurement (only when a trusted decoder is available), and a result for every check. Missing decoder support is not_measured, not a fabricated pass.

## Safety boundary

This profile is read-only. It must not extract files to system directories, register codecs, change audio devices or launch media players.
