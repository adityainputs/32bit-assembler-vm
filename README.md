# 32-bit Two-Pass Assembler & Virtual Machine Emulator

A standalone systems toolchain written in C++17 implementing a **two-pass assembler** (`asm.cpp`) and a **32-bit virtual machine emulator** (`emu.cpp`) for the SIMPLE 4-register accumulator-stack instruction set architecture, extended with hardware multiplication, division, and divide-by-zero fault trapping.

## Architecture Overview

- **Word Size:** Fixed 32-bit instructions and data words
- **Instruction Format:** Upper 24 bits = signed two's complement operand (`int32_t`), lower 8 bits = opcode (`0x00`–`0x14`)
- **Registers:** `A` (primary accumulator), `B` (secondary accumulator/stack cache), `PC` (program counter), `SP` (stack pointer)
- **Memory Model:** Flat 32-bit word-addressed virtual RAM loaded directly from zero-indexed `.o` binary machine code

## Key Engineering Highlights

- **Two-Pass Symbol Resolution:** Pass 1 strips comments/whitespace via `std::stringstream`, validates labels, and populates an $O(1)$ `std::unordered_map` symbol table to resolve forward branch references. Pass 2 computes PC-relative jump offsets and bit-packs instructions.
- **Bit-Accurate Binary Encoding & Decoding:** Masks signed operands (`& 0xFFFFFF`) before shifting left by 8 bits to protect the opcode byte; decodes operands using signed arithmetic right shift (`inst >> 8`) to preserve two's complement negative offsets.
- **Multi-Base Literal Parsing & Diagnostics:** Supports decimal, hexadecimal (`0x`), and octal operands via `strtol`, reporting duplicate labels, bogus mnemonics, missing operands, and undefined symbols.
- **Custom ISA Extensions & Fault Handling:** Adds `mul` (opcode `19`) and `div` (opcode `20`) with a runtime divide-by-zero hardware trap that prints the faulting `PC` and halts safely.

## Instruction Set Summary

| Opcode | Mnemonic | Operand | Operation |
| :---: | :--- | :--- | :--- |
| `0` | `ldc` | value | `B = A; A = value` |
| `1` | `adc` | value | `A = A + value` |
| `2` | `ldl` | offset | `B = A; A = memory[SP + offset]` |
| `3` | `stl` | offset | `memory[SP + offset] = A; A = B` |
| `4` | `ldnl` | offset | `A = memory[A + offset]` |
| `5` | `stnl` | offset | `memory[A + offset] = B` |
| `6` | `add` | — | `A = B + A` |
| `7` | `sub` | — | `A = B - A` |
| `8` | `shl` | — | `A = B << A` |
| `9` | `shr` | — | `A = B >> A` |
| `10` | `adj` | value | `SP = SP + value` |
| `11` | `a2sp` | — | `SP = A; A = B` |
| `12` | `sp2a` | — | `B = A; A = SP` |
| `13` | `call` | offset | `B = A; A = PC; PC = PC + offset` |
| `14` | `return` | — | `PC = A; A = B` |
| `15` | `brz` | offset | `if (A == 0) PC = PC + offset` |
| `16` | `brlz` | offset | `if (A < 0) PC = PC + offset` |
| `17` | `br` | offset | `PC = PC + offset` |
| `18` | `HALT` | — | Stop CPU execution |
| `19` | `mul` | — | `A = B * A` *(custom extension)* |
| `20` | `div` | — | `A = B / A` with divide-by-zero trap *(custom extension)* |
| — | `data` | value | Allocate 32-bit word in memory |
| — | `SET` | value | Define assemble-time constant (zero memory footprint) |

## Build & Usage

### Compile
```bash
# Linux / macOS
g++ -std=c++17 -Wall -Wextra -O2 asm.cpp -o asm
g++ -std=c++17 -Wall -Wextra -O2 emu.cpp -o emu

# Windows (PowerShell / MinGW)
g++ -std=c++17 -Wall -Wextra -O2 asm.cpp -o asm.exe
g++ -std=c++17 -Wall -Wextra -O2 emu.cpp -o emu.exe
```

### Assemble & Run
```bash
./asm tests/mean.asm       # Generates tests/mean.o (binary) and tests/mean.lst (listing)
./emu tests/mean.o         # Executes machine code and dumps final register/memory state
```

### Sample Emulator Output (`tests/mean.asm`)
```text
--- STARTING CPU EXECUTION ---

--- EXECUTION HALTED ---
Total Instructions Run: 102
Register A:  36 (Hex: 00000024)
Register B:  25 (Hex: 00000019)
Register PC: 34 (Hex: 00000022)
Register SP: 0 (Hex: 00000000)
```

## Test Suite (`tests/`)

| File | What It Verifies |
| :--- | :--- |
| `bsort.asm` | In-place bubble sort using pointer arithmetic (`ldnl`/`stnl`) and nested backward loops |
| `mean.asm` | Array summation loop and custom `div` opcode verification |
| `poly.asm` | Polynomial evaluation using custom `mul` opcode and memory storage |
| `test2.asm` | Assembler error diagnostics (duplicate labels, invalid mnemonics, missing operands) |
| `test3.asm` | Zero-memory `SET` constant directive resolution |
| `test4.asm`–`test6.asm` | Stack frames (`call`/`return`/`adj`), forward branching, and negative two's complement offsets |