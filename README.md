# Super Odyssey PC Recomp

An independent C++20 research project exploring a native desktop runtime and static recompilation pipeline for legally supplied software.

> This repository is an independent implementation. It does not contain Nintendo code, game data, keys, or copyrighted assets, and it does not bypass console security or DRM. The project is experimental and is not a playable Super Mario Odyssey port.

## Targets

- Windows 10/11 x64
- Linux x86_64 (ARM64 support is planned)
- C++20 and CMake
- Vulkan graphics backend (planned)

## Current capabilities

- Bounded binary image access and little-endian instruction reads.
- AArch64 decoding for NOP, direct/register branches, conditional branches, returns, ADD/SUB immediate, ADR/ADRP, MOVZ/MOVK and unsigned-immediate LDR/STR.
- Linear instruction listing with guest addresses.
- Basic control-flow graph construction with direct branch targets and fallthrough edges.
- First IR lowering pass for the supported instruction subset, preserving register operands, immediates, branch destinations and condition codes.
- Explicit accounting for instructions that are not yet translatable.
- Cross-platform CI and a GitHub Pages project site.

The current output is an inspectable intermediate representation, not native machine code. It does not parse Switch executable containers, translate arbitrary game code, implement Horizon services, or render the game.

## Project layout

- `include/odyssey/core` — binary image abstraction
- `include/odyssey/recompiler` — decoder, analyzer and control-flow graph
- `include/odyssey/ir` — IR model and lowering interface
- `include/odyssey/runtime` — runtime lifecycle and guest memory
- `include/odyssey/kernel` — IPC service contracts
- `include/odyssey/graphics`, `audio`, `input`, `platform` — host subsystem interfaces
- `src` — current implementation
- `tests` — decoder, image, CFG and IR lowering tests
- `docs` — architecture documentation and website
- `.github/workflows` — cross-platform CI and Pages deployment

## Build

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
ctest --test-dir build --output-on-failure
```

The CLI prints the decoded control-flow blocks and their lowered IR operations:

```sh
./build/odyssey-recomp path/to/aarch64-image.bin
```

See [ARCHITECTURE.md](docs/ARCHITECTURE.md) and the [project website](https://frozican.github.io/super-odyssey-pc-recomp/).
