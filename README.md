# ESP32-S3-CPU6502 — Fast V7

A standalone, educational MOS 6502 / NES Ricoh 2A03 CPU emulator in C++ for **ESP32-S3** and Arduino. This repository contains the processor and a simple test bus, not a complete NES emulator or VGA driver.

## Performance — Fast V7

Measured on real ESP32-S3 hardware at 240 MHz, with the CPU benchmark running on core 1 (December 10, 2026).

| Version | CPU only | CPU + VGA |
| --- | ---: | ---: |
| Original benchmark | 2.397 MHz | 2.056 MHz |
| Fast V5 | 6.360 MHz | 5.457 MHz |
| Fast V6 | 6.361 MHz | 5.457 MHz |
| **Fast V7** | **8.772 MHz** | **7.526 MHz** |

Fast V7 is approximately 37.9% faster than Fast V5 and 3.66 times faster than the original benchmark. With external VGA active, throughput reached about 4.20 times the nominal NTSC NES CPU frequency. VGA reduced throughput by approximately 14.21%.

The separate NES/VGA integration benchmark sustained **59.09 FPS**: about 3.629 ms CPU time, 3.870 ms synthetic rendering and 9.422 ms swap wait per frame; no over-budget frames in the steady-state 60-frame samples. These measurements describe a synthetic workload, not full NES game or PPU/APU performance. VGA is not included here.

## Features

- All 256 opcode entries, including official instructions and selected unofficial instructions; unsupported opcodes deliberately halt.
- NES-style RAM mirroring, IRQ/NMI handling at instruction boundaries, and selected dummy bus accesses.
- Classic `clock()` execution and fast `runCycles(budget)` execution.
- Fast V7 uses a compile-time template specialization per opcode combination (addressing mode, operation, base cycles), replacing two indirect member-function calls with one handler-table dispatch.
- Optimized inline bus reads/writes; no VGA dependency or second emulation task.

## Installation and use

Install the repository as an Arduino library (ZIP or library folder), select an ESP32-S3 board, and include `NES_esp32.h`. The wrapper contains only a CPU and test bus. Call `nes.clock()` for single-cycle stepping, or `nes.cpu().runCycles(n)` to advance a batch of emulated CPU cycles.

```cpp
#include <NES_esp32.h>

static NES_esp32 nes;

void setup() {
    Serial.begin(115200);
    const uint8_t program[] = {0xE8, 0x4C, 0x00, 0x80}; // INX; JMP $8000
    nes.bus().load(0x8000, program, sizeof(program));
    nes.bus().cpuWrite(0xFFFC, 0x00);
    nes.bus().cpuWrite(0xFFFD, 0x80);
    nes.reset();
}

void loop() {
    uint32_t executed = nes.cpu().runCycles(1000);
    Serial.printf("Cycles: %lu, X: %u\n",
                  (unsigned long)executed, nes.cpu().registers().X);
    delay(100);
}
```

`runCycles()` returns the number of cycles actually consumed (possibly fewer if halted). The caller is responsible for scheduling peripherals and interrupt events. Instructions execute their effects at instruction boundaries, not one bus transaction per clock cycle.

## Source files

| File | Purpose |
| --- | --- |
| `src/cpu6502.h`, `src/cpu6502.cpp` | CPU registers, addressing modes, instructions, IRQ/NMI and execution |
| `src/cpu6502_opcodes.cpp` | Classic 256-entry opcode table |
| `src/cpu6502_fast_dispatch.inc` | Fast V7 template handlers and dispatch table, included by CPU implementation |
| `src/bus.h`, `src/bus.cpp` | 2 KiB mirrored RAM and test memory |
| `src/NES_esp32.h`, `src/NES_esp32.cpp` | CPU-only compatibility wrapper |

## Validation

See [TEST_RESULTS.md](TEST_RESULTS.md) for historical hardware regression results and Fast V7 validation.

Included Arduino examples (Serial Monitor at **115200 baud**):

- [Nestest_5000_Check](examples/Nestest_5000_Check) — 5000 CPU reference states (PC, opcode, A, X, Y, status, SP and cycle count).
- [InstrTestV5_All16](examples/InstrTestV5_All16) — instruction test suite.
- [IRQ_NMI_MainLibrary](examples/IRQ_NMI_MainLibrary) — interrupt scenarios.
- [Russian test instructions](examples/README_RU.txt).

## Current limitations

This is a CPU-focused project. Unsupported opcodes halt; the core is not fully bus-cycle accurate and interrupt latency is approximated. NES decimal arithmetic is disabled. The test bus is not a real cartridge or peripheral memory map. Cartridge mappers, PPU, APU, controllers, DMA and full console integration are separate future work.

## License and credits

Our emulator implementation and the Arduino verification sketch are released under the **MIT License** (see [LICENSE](LICENSE)).

The `nestest` CPU test ROM and reference log are attributed to **Kevin Horton (kevtris)** by the [NESdev Wiki's Emulator tests page](https://www.nesdev.org/wiki/Emulator_tests). This is the source used to find the test during development. The test ROM and trace are third-party fixtures, not original code authored for this project. Their redistribution terms are separate from the MIT license for the emulator source.

- **Documentation and test index (primary reference):** [NESdev Wiki — Emulator tests](https://www.nesdev.org/wiki/Emulator_tests)
- **Archival mirror of the test files:** [christopherpow/nes-test-roms — other](https://github.com/christopherpow/nes-test-roms/tree/master/other)

NESdev explicitly notes that many old download links are broken and points to that archive.

