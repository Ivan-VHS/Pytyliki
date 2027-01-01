# Pytyliki: media-generation quality lane

Project-specific prompt and validation tools for explanatory hardware, processor and systems media.

**Scope:** diagrams, instructional GIFs, carefully labeled conceptual clips and supporting audio. Generated art is not hardware telemetry, and no benchmark value may be invented.

## Use

```bash
python media_generation/prompt_builder.py --modality image --brief "Show the CPU cache hierarchy as a clearly labeled explanatory diagram"
python media_generation/prompt_builder.py --modality gif --brief "Illustrate one memory-access sequence" --motion "Keep labels and scale fixed"
python media_generation/prompt_builder.py --modality video --brief "Explain a bounded benchmark workflow"
python media_generation/prompt_builder.py --modality audio --brief "Create a quiet instructional ambience"
python media_generation/quality_gate.py
python -m unittest discover -s tests -p 'test_media_generation*.py' -v
```

## Quality boundary

The profile in `profile.v1.json` is tuned for legible engineering diagrams, stable explanatory animation, 1080p/30 video inspection and 48 kHz/24-bit stereo audio. Manifest checks validate safe paths, SHA-256 provenance and available technical metadata. Install FFmpeg/ffprobe for full media inspection.

Actual benchmark plots must originate from captured test output; a model-generated chart is never evidence of processor performance.

## OpenAI capability limits (reviewed 2027-01-01)

GPT Image 2.6 is the current image/GIF path. Sora Web/App and its API were discontinued in 2026, so video rendering needs a separately configured provider or local toolchain. ChatGPT Work sound generation is interactive rather than a public API and currently supports instrumental music, effects, ambience and speech.

Human review remains required. A technical pass does not establish factual accuracy.
