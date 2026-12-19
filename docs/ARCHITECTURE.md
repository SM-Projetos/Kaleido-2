# Architecture

## Goals

- Keep audio acquisition and DSP away from the GUI thread.
- Keep the render path allocation-free after the scene-graph node is created.
- Transfer only compact spectrum magnitudes to the renderer.
- Keep the renderer independent of the audio input implementation.

## Data flow

1. `AudioInputWorker` runs on a dedicated `QThread` and reads the default Qt audio input.
2. Samples are downmixed to mono and passed to `FftProcessor`.
3. The processor applies a Hann window, runs an in-place radix-2 FFT, maps bins to 64 logarithmic bands, and applies attack/release smoothing.
4. `SpectrumFrame` publishes each band using atomic values.
5. `SpectrumItem` reads the latest values from `updatePaintNode()` and updates one dynamic vertex buffer containing all bars.

## Threading contract

- The audio worker owns `QAudioSource` and its input device.
- The GUI thread owns QML properties and item configuration.
- The Qt Quick render thread owns scene-graph node updates.
- The shared spectrum frame is the only cross-thread data path; it uses atomics and performs no locking.

## Rendering

The initial renderer uses one `QSGGeometryNode` with colored triangles for all bars. It does not create one QML object per bar. The renderer is deliberately simple and can later gain peak-hold, configurable band count, or alternate styles without changing the DSP pipeline.

## Current scope

This first implementation analyzes the system's default audio input. It does not yet analyze audio being played by another application or a built-in media player. System loopback and player integration must be added explicitly after validating the core renderer and platform audio behavior.
