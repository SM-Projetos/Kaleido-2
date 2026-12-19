# Kaleido

Kaleido is a Linux-first audio player and real-time visualizer built with C++20 and Qt 6.

## Current implementation

- Local audio-file playback through `QMediaPlayer`.
- Decoded PCM tap through `QAudioBufferOutput` (Qt 6.8+, FFmpeg backend).
- DSP on a dedicated worker thread.
- 2048-sample radix-2 FFT, 512-sample hop, Hann window and 64 logarithmic bands.
- One Qt Quick Scene Graph geometry node renders all spectrum bars.

## Requirements

- CMake 3.21+
- C++20 compiler
- Qt 6.8+ (Core, Gui, Qml, Quick, Multimedia)
- Qt Multimedia FFmpeg backend for `QAudioBufferOutput`

## Build

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
```

## Important limitations

The current prototype plays local files selected by the user. It does not yet provide playlists, metadata/lyrics, system-wide audio loopback, or persistent settings. `QAudioBufferOutput` is documented by Qt as supported with the FFmpeg multimedia backend.

Performance figures are targets until measured on real hardware. See `docs/PERFORMANCE.md`.
