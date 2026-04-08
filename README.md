# 6502 Emulator

A MOS 6502 CPU emulator written in C++, capable of running the original **WozMon** (Apple 1 monitor) by Steve Wozniak (1976).

## Features

- Full MOS 6502 instruction set
- 64KB emulated memory
- Memory-mapped I/O (Apple 1 PIA chip at `$D010`-`$D013`)
- ELF binary loader (extracts `.text` section)
- Raw binary loader
- WozMon compatible

## Project Structure

```
.
├── headers/
│   ├── CPU.h
│   ├── Memory.h
│   └── helpers.h
├── src/
│   ├── main.cpp
│   ├── CPU.cpp
│   ├── Memory.cpp
│   └── helpers.cpp
└── asms/
    └── wozmon.bin
```

## Dependencies

- C++17 or later
- CMake
- Linux (uses POSIX terminal APIs)

## Build

```bash
mkdir build && cd build
cmake ..
make
```

## Usage

### Run WozMon

```bash
./build/6502 asms/wozmon.bin
```

The emulator loads `wozmon.bin` at address `$FF00` and starts execution. You will see a `\` prompt — this is the WozMon ready for input.

## WozMon Commands

### Examine memory

```
FF00.FF20
```

Displays memory contents from `$FF00` to `$FF20`.

### Write bytes to memory

```
0: A9 41 8D 12 D0 4C 00 FF
```

Writes bytes starting at address `$0000`.

### Run a program

```
0R
```

Executes code starting at address `$0000`.

### Example program — prints "ABC" and returns to WozMon

Load it:
```
0: A9 41 8D 12 D0 A9 42 8D 12 D0 A9 43 8D 12 D0 4C 00 FF
```

Run it:
```
0R
```

## Notes

- Programs should end with `JMP $FF00` (`4C 00 FF`) to return to WozMon, not `RTS` — WozMon calls programs with `JMP`, not `JSR`
- Characters are Apple 1 style: bit 7 is always set (`'A'` = `$C1`)
- CR is `$8D`
