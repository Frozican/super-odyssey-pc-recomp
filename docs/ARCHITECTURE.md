# Architecture

The project separates guest-code analysis from host platform services. The core library remains C++20 and does not depend on a particular graphics or windowing API.

## Implemented pipeline

1. **Binary image** — loads bytes and provides bounded little-endian 32-bit reads.
2. **AArch64 decoder** — recognizes an explicit subset of integer and control-flow instructions.
3. **Linear analyzer** — decodes aligned instruction words and assigns guest addresses.
4. **Control-flow builder** — identifies leaders, splits the instruction stream into basic blocks, and links direct branch targets and fallthrough paths.
5. **IR lowering** — maps decoded instructions into typed IR operations while retaining guest addresses, operands, immediates, widths and branch semantics.
6. **IR interpreter** — executes a restricted subset against a bounded guest-memory object with a deterministic instruction budget.

## Interpreter semantics and current limits

- Arithmetic operations wrap to their declared 32- or 64-bit width.
- Register 31 is treated as the zero register for ordinary data operations; ADD/SUB immediate use it as the stack pointer in the base/destination position.
- MOVZ writes a shifted immediate. MOVK is retained in the IR but currently rejected by the interpreter until its halfword shift is represented explicitly.
- Loads and stores use the byte width decoded from the instruction's size field and perform checked little-endian memory access.
- CBZ/CBNZ test the selected register and branch to the absolute guest destination.
- Direct B transfers to an analyzed block. RET halts the harness.
- B.cond is represented but rejected until NZCV flag production and condition evaluation are implemented.
- BL/BLR are represented but rejected until call/return state is modeled.
- Unknown instructions, missing branch targets, ambiguous control flow and out-of-range memory accesses produce explicit errors.
- The instruction budget prevents accidental infinite loops during tests.

This interpreter is a deterministic engineering harness for the currently supported IR, not a full AArch64 implementation or a playable game runtime.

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

1. Complete MOVK shift metadata and add NZCV flag semantics.
2. Add call/return state and broader AArch64 decoding.
3. Add function discovery and relocation/symbol metadata.
4. Implement a larger deterministic guest-memory/runtime test harness.
5. Add concrete desktop platform, input, audio and graphics backends behind the existing interfaces.
