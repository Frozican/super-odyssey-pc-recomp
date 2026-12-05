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
- Typed IR lowering with explicit branch-test kinds (NZCV, zero, non-zero) and memory access widths.
- A deterministic IR interpreter for a deliberately limited subset: arithmetic, MOVZ/MOVK, address materialization, checked loads/stores, direct branches, CBZ/CBNZ and returns.
- Bounded guest-memory accesses and an instruction budget that stops runaway control flow.
- Cross-platform CI and a GitHub Pages project site.

The interpreter is a development/test harness, not a complete AArch64 CPU. It does not yet execute B.cond, calls, arbitrary instructions, Switch executable containers or game services. It is not a playable game, native code generator or complete game runtime. Unsupported behavior returns an explicit error instead of being silently approximated.

## Project layout

- `include/odyssey/core` — binary image abstraction
- `include/odyssey/recompiler` — decoder, analyzer and control-flow graph
- `include/odyssey/ir` — IR model, lowering and interpreter
- `include/odyssey/runtime` — runtime lifecycle and guest memory
- `include/odyssey/kernel` — IPC service contracts
- `include/odyssey/graphics`, `audio`, `input`, `platform` — host subsystem interfaces
- `src` — implementation
- `tests` — decoder, image, CFG, lowering and interpreter tests
- `docs` — architecture documentation and website
- `.github/workflows` — cross-platform CI and Pages deployment

## Build

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
ctest --test-dir build --output-on-failure
```

The CLI prints decoded control-flow blocks and lowered IR operations:

```sh
./build/odyssey-recomp path/to/aarch64-image.bin
```

See [ARCHITECTURE.md](docs/ARCHITECTURE.md) and the [project website](https://frozican.github.io/super-odyssey-pc-recomp/).
