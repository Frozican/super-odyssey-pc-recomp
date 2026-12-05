# Architecture

The project separates guest-code analysis from host platform services. The core library remains C++20 and does not depend on a particular graphics or windowing API.

## Implemented pipeline

1. **Binary image** — loads bytes and provides bounded little-endian 32-bit reads.
2. **AArch64 decoder** — recognizes a growing, explicit subset of integer and control-flow instructions.
3. **Linear analyzer** — decodes aligned instruction words and assigns guest addresses.
4. **Control-flow builder** — identifies leaders, splits the instruction stream into basic blocks, and links direct branch targets and fallthrough paths.
5. **IR foundation** — typed operation, value, block and function structures are ready for a later lowering pass.

Supported decoder families currently include NOP, RET, B/BL, B.cond, CBZ/CBNZ, BR/BLR, ADD/SUB immediate, ADR/ADRP, MOVZ/MOVK and unsigned-immediate integer LDR/STR.

## Control-flow graph rules

- The first instruction is a block leader.
- A known in-range direct branch target starts a block.
- The instruction after a block-ending instruction starts a new block.
- Conditional branches have a target edge and a fallthrough edge.
- Unconditional direct branches have only their target edge.
- Returns and indirect BR instructions terminate a block.
- Targets outside the analyzed image are not added as internal graph edges.

The current builder works on a supplied linear instruction range. It does not discover function boundaries or resolve indirect destinations.

## Subsystem contracts

- **Runtime** owns lifecycle and frame execution.
- **Guest memory** provides checked address-range access.
- **Kernel** exposes named IPC services through request/response interfaces.
- **Graphics** owns frame lifecycle and presentation; Vulkan is a future backend.
- **Audio** accepts interleaved floating-point samples.
- **Input** returns normalized controller state, independent of host devices.
- **Platform** supplies host information, user-data paths and a monotonic clock.

These are still interface contracts. Concrete OS, graphics, audio, input and kernel service implementations have not been completed.

## Next engineering stages

1. Add decoder coverage for common load/store addressing modes, logical operations, shifts and conditional selects.
2. Introduce typed IR lowering for supported instructions.
3. Add function discovery and relocation/symbol metadata.
4. Implement a small deterministic guest-memory/runtime test harness.
5. Add concrete desktop platform, input, audio and graphics backends behind the existing interfaces.

Unsupported instructions and services must remain explicit diagnostics; they must never be treated as successfully translated.
