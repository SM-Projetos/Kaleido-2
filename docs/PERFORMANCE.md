# Performance validation

## Targets (not yet measured)

- 60 FPS on a 60 Hz display while audio is playing.
- FFT analysis below 5 ms per hop on the reference desktop.
- No recurring heap allocation in the scene-graph update path after node creation.
- No FFT work on the GUI thread.
- No unbounded backlog of decoded audio buffers.
- No sustained growth in memory use.

## Measurements to collect

- Frame time and dropped frames with Qt Quick Profiler.
- CPU usage split by GUI, DSP worker, and render threads.
- GPU utilization and active Qt Quick graphics backend.
- Decoded-buffer cadence and processing duration.
- Queue delay between buffer emission and DSP completion.
- Memory stability during a 30-minute run.

## Test matrix

- FFmpeg multimedia backend enabled and unavailable.
- MP3, WAV, FLAC, Ogg Vorbis and AAC where supported by the installed backend.
- 44.1 kHz and 48 kHz media.
- Mono and stereo sources.
- Quiet, typical and high-amplitude material.
- Window resize, minimize/restore and display refresh-rate changes.
- OpenGL and Vulkan-backed Qt Quick where supported by the installed Qt build.

## Important

The targets above are engineering goals, not measured results. Record actual hardware, Qt version, multimedia backend, graphics backend, sample rate, media format and test conditions before comparing builds.
