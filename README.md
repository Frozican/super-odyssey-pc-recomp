# Super Odyssey PC Recomp

An independent C++20 research project exploring a native desktop runtime and static recompilation pipeline for legally supplied software.

> This repository is an independent implementation. It does not contain Nintendo code, game data, keys, or copyrighted assets, and it does not bypass console security or DRM. The initial code is a development skeleton, not a playable port or a working Super Mario Odyssey converter.

## Targets

- Windows 10/11 x64
- Linux x86_64 (ARM64 support is planned)
- C++20 and CMake
- Vulkan graphics backend (planned)

## Project layout

- `include/odyssey/core` — binary image abstraction
- `include/odyssey/recompiler` — AArch64 decoder and analyzer
- `include/odyssey/ir` — intermediate representation types
- `include/odyssey/runtime` — runtime lifecycle and guest memory
- `include/odyssey/kernel` — IPC service contracts
- `include/odyssey/graphics`, `audio`, `input`, `platform` — host subsystem interfaces
- `src` — current implementation
- `tests` — core tests
- `docs` — project documentation and website
- `.github/workflows` — cross-platform CI and Pages deployment

See [ARCHITECTURE.md](docs/ARCHITECTURE.md) for module responsibilities and [the project website](https://frozican.github.io/super-odyssey-pc-recomp/) for the roadmap.

## Build

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
ctest --test-dir build --output-on-failure
```

The current decoder recognizes only AArch64 NOP, RET, B and BL instructions. It is an initial testable core, not a complete recompiler.
