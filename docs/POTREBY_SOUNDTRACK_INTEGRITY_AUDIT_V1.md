# Potreby soundtrack integrity audit v1

Pytyliki's contribution is a read-only systems-integrity check. It does not
decode, generate, render, normalize, transcode or play audio. Audio analysis
and DSP remain in VentuSample.

## Input evidence

The local import package provides six normalized MP3 files and a manifest. The runtime consumes them only during active Fight-screen gameplay; menu, selection, planning, result and gallery screens stay silent.. The runtime consumes them only during active Fight-screen gameplay; menu, selection, planning, result and gallery screens stay silent.
containing file size, SHA-256, sample rate, channels and gameplay context.
The expected profile is 48 kHz, stereo, six unique tracks. The second
Terminal Knockout 2 upload is an identical duplicate and is not a seventh asset.

## Audit steps

1. Resolve the declared asset directory without following symlinks outside
   the configured root.
2. Require exactly the six manifest-approved filenames.
3. Read each file as opaque bytes and verify exact size and SHA-256.
4. Reject unexpected files, duplicate identifiers, path traversal and
   digest mismatches.
5. Record whether the optional `ffplay` executable is discoverable; do not
   launch it during a read-only audit.
6. Emit an evidence report without changing the source tree.

## Non-claims

A matching digest proves byte identity only. It does not prove audio quality,
integrated loudness, true peak, loop quality, licence or device compatibility.
The audit should also verify that no playlist or menu flow schedules a track before Fight. The audit should also verify that no playlist or menu flow schedules a track before Fight. Those outcomes require their owning VentuSample, SAM and OPlague reviews.