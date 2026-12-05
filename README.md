# Super Odyssey PC Recomp

An independent C++20 research project exploring a native desktop runtime and static recompilation pipeline for legally supplied software.

> This repository is an independent implementation. It does not contain Nintendo code, game data, keys, or copyrighted assets, and it does not bypass console security or DRM. The initial code is a development skeleton, not a playable port or a working Super Mario Odyssey converter.

## Targets

- Windows 10/11 x64
- Linux x86_64 (ARM64 support is planned)
- C++20 and CMake
- Vulkan graphics backend (planned)

## Build

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
ctest --test-dir build --output-on-failure
```

The first milestone is a clean, testable architecture: binary input abstractions, AArch64 instruction decoding interfaces, an intermediate representation, and a minimal analysis pipeline. Execution, operating-system compatibility, graphics, and audio will be developed in later milestones.

See [the project website](https://frozican.github.io/super-odyssey-pc-recomp/) for the roadmap and architecture.