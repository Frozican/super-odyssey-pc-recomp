# Architecture

The project is split into small interfaces so the guest-side model does not depend on a specific desktop API.

## Current implementation

- **Core** — bounded binary image access and little-endian word reads.
- **Recompiler** — a deliberately small AArch64 decoder (NOP, RET, B and BL) and linear instruction analysis.
- **IR** — initial typed operation, basic-block and function structures.
- **Tests** — verifies byte order, instruction recognition and address progression.

The decoder is not a complete AArch64 implementation. Unknown instructions remain explicitly marked as unknown; they are never silently treated as valid operations.

## Subsystems and contracts

- **Runtime** owns lifecycle and frame execution.
- **Guest memory** provides checked address-range access.
- **Kernel** exposes named IPC services through request/response interfaces.
- **Graphics** owns frame lifecycle and presentation; Vulkan is a future backend, not a dependency of the core.
- **Audio** accepts interleaved floating-point samples.
- **Input** returns a normalized controller state, independent of host devices.
- **Platform** supplies host information, user-data paths and a monotonic clock.

These are interface contracts only. Concrete OS, graphics, audio and input backends have not been implemented yet.

## Data flow

1. A caller supplies a binary image.
2. The analyzer reads aligned 32-bit words.
3. The AArch64 decoder classifies each supported instruction.
4. A later pass will build control-flow blocks and lower instructions into the IR.
5. The runtime will execute translated operations while calling kernel and host subsystem interfaces.

## Portability rules

- Keep platform headers out of the core and recompiler.
- Use fixed-width integer types for guest-visible values.
- Validate all guest memory ranges before access.
- Keep host graphics/audio handles behind backend interfaces.
- Unsupported instructions and services must produce explicit diagnostics.
