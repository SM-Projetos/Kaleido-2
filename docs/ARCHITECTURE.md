# Architecture

## Goals

- Keep decoded audio processing away from the GUI thread.
- Keep the render path allocation-free after the scene-graph node is created.
- Transfer only compact spectrum magnitudes to the renderer.
- Keep the renderer independent of the playback implementation.

## Data flow

1. `QMediaPlayer` decodes the selected local audio file and sends audio to `QAudioOutput`.
2. `QAudioBufferOutput` exposes the matching decoded PCM buffers.
3. The buffer signal is delivered to `AudioBufferWorker` on a dedicated `QThread` using a queued connection.
4. The worker downmixes supported PCM sample formats to mono and passes samples to `FftProcessor`.
5. The processor applies a Hann window, runs an in-place radix-2 FFT, maps bins to 64 logarithmic bands, and applies attack/release smoothing.
6. `SpectrumFrame` publishes each band using atomic values.
7. `SpectrumItem` reads the latest values from `updatePaintNode()` and updates one dynamic vertex buffer containing all bars.

## Threading contract

- `QMediaPlayer`, `QAudioOutput`, `QAudioBufferOutput`, QML and item configuration belong to the GUI thread.
- `AudioBufferWorker` and `FftProcessor` belong to the DSP worker thread.
- The Qt Quick render thread owns scene-graph node updates.
- The shared spectrum frame is the cross-thread data path; it uses atomic values and performs no locking.

## Rendering

The renderer uses one `QSGGeometryNode` with colored triangles for all bars. It does not create one QML object per bar. A single lightweight QML timer requests scene-graph updates while playback is active; it does not perform DSP.

## Audio backend constraint

Qt documents `QAudioBufferOutput` as available since Qt 6.8 and supported only by the FFmpeg multimedia backend. If the backend does not provide decoded buffers, playback may still work but the spectrum will not receive samples. This must be verified on each deployment target.

## Current scope

This first version supports local audio-file playback. It does not yet implement playlists, metadata/lyrics, global system loopback, seeking controls, or persisted preferences.
