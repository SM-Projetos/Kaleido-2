# Kaleido

Kaleido is a Linux-first audio visualization application built with C++ and Qt 6.

## Development

The initial implementation is being developed on a dedicated feature branch. See `docs/ARCHITECTURE.md` for the design and `docs/PERFORMANCE.md` for performance goals and validation methodology.

## Requirements

- CMake 3.21+
- C++20 compiler
- Qt 6 (Quick, Multimedia, ShaderTools)
- Qt 6 development tools

## Build

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
```

## Status

Early development. Performance targets are design goals until measured on target hardware.
