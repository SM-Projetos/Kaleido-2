# Performance validation

## Targets (not yet measured)

- 60 FPS on a 60 Hz display.
- FFT analysis below 5 ms per hop on the reference desktop.
- No recurring heap allocation in the scene-graph update path.
- No FFT work on the GUI thread.
- No unbounded queue of stale spectrum frames.

## Measurements to collect

- Frame time and dropped frames with Qt Quick Profiler.
- CPU usage split by GUI, audio worker, and render threads.
- GPU utilization and render backend.
- Audio callback/read cadence and processing duration.
- Memory stability during a 30-minute run.

## Test matrix

- No input device.
- Silent input.
- Low-level and high-level signal.
- 44.1 kHz and 48 kHz devices.
- Mono and stereo input.
- Window resize and minimize/restore.
- OpenGL and Vulkan-backed Qt Quick where supported by the installed Qt build.

## Important

The targets above are engineering goals, not measured results. Record actual hardware, Qt version, graphics backend, sample rate, and test conditions before comparing builds.
