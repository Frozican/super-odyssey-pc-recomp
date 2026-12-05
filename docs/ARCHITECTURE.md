# Architecture

The project separates guest-code analysis from host platform services. The core library remains C++20 and does not depend on a particular graphics or windowing API.

## Implemented pipeline

1. **Binary image** — loads bytes and provides bounded little-endian 32-bit reads.
2. **AArch64 decoder** — recognizes an explicit subset of integer and control-flow instructions.
3. **Linear analyzer** — decodes aligned instruction words and assigns guest addresses.
4. **Control-flow builder** — identifies leaders, splits the instruction stream into basic blocks, and links direct branch targets and fallthrough paths.
5. **IR lowering** — maps supported decoded instructions into typed IR operations while retaining guest addresses, register operands, immediate values, widths and condition codes.

## IR lowering semantics

- ADD/SUB immediate retain source and destination registers and apply the encoded optional 12-bit shift to the immediate.
- ADR resolves its PC-relative offset to an absolute guest address.
- ADRP resolves its page-relative offset against the current instruction's 4 KiB-aligned page.
- MOVZ/MOVK retain the shifted 16-bit immediate and destination register. MOVK remains a distinct operation because it preserves other destination-register bits.
- LDR/STR unsigned-offset operations retain the base register, data register and byte offset.
- Direct B/BL and conditional branch operations carry absolute guest destinations.
- BR/BLR retain the target register.
- Unknown instructions become IR Unknown operations and increment a per-function unsupported count.

This is a semantic IR representation, not yet an executable interpreter or native code generator. In particular, register state, flags, memory faults, calling conventions and precise CPU side effects are not executed yet.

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

1. Expand decoder coverage and add precise flag/condition semantics.
2. Add an IR verifier and deterministic interpreter for the supported subset.
3. Add function discovery and relocation/symbol metadata.
4. Implement a small deterministic guest-memory/runtime test harness.
5. Add concrete desktop platform, input, audio and graphics backends behind the existing interfaces.

Unsupported instructions and services must remain explicit diagnostics; they must never be treated as successfully translated.
