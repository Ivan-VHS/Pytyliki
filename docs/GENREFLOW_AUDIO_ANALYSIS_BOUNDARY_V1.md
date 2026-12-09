# GENREFLOW audio ownership boundary v1

**Status:** Pytyliki audio companion APIs are retired and are not shipped.  
**Musical semantics and compiler policy:** Reaper / GENREFLOW  
**Audio generation, processing, analysis and offline rendering:** VentuSample  
**Pytyliki role:** processor/system inspection, bounded compute and measurements outside the audio domain

## Ownership

GENREFLOW genre definitions, composition semantics, source parsing, musical
event generation and compiler policy belong to Reaper. VentuSample owns
Standard MIDI File import, audio generation, offline DSP, rendered-audio
analysis and audio measurement.

Pytyliki does not own an audio runtime, DSP library, loudness API, genre
fingerprint API, MIDI parser, synthesis engine, effect rack or real-time audio
host. The former standalone audio-analysis companion has been removed from
Pytyliki's CMake graph, installed headers, tests and examples.

## Integration rule

1. Reaper compiles GENREFLOW composition semantics and emits its supported
   interchange representation.
2. VentuSample owns any audio import, rendering, processing, comping, mastering
   and signal analysis that follows.
3. Cross-project reuse requires an explicit versioned public interface owned
   and tested by VentuSample. Pytyliki is not a dependency for audio analysis.

This is an ownership boundary, not a claim that every possible audio
measurement is already implemented in VentuSample. Capabilities must be
backed by VentuSample source, build targets, fixtures and tests before being
marked complete.

## Verification

Pytyliki's build must not define `pytyliki_audio_dsp`, install audio headers,
or register audio-analysis CTests. Its feature matrix marks Audio/DSP as not
shipped. The DSP migration record remains the source of truth for transferred
processing modules and their VentuSample ownership.
