# Chip-8 Emulator (SDL3)

![License](https://img.shields.io/badge/license-MIT-blue.svg)
![Standard](https://img.shields.io/badge/standard-C%2B%2B17-green.svg)
![SDL3](https://img.shields.io/badge/SDL-3.0-orange)

A performant, CHIP-8 interpreter written in C using the **SDL3** library. This project implements the core instruction set of the CHIP-8 virtual machine, capable of running classic ROMs like Pong, Tetris, and Space Invaders.




## Features

* **SDL3 Integration:** Utilizes the latest Simple DirectMedia Layer (SDL3) for modern windowing, input, and audio handling.
* **Full Opcode Support:** Implements all standard CHIP-8 opcodes.

## Controls

The original COSMAC VIP keypad had a hexadecimal layout. This emulator maps them to the left side of a modern QWERTY keyboard:

| Chip-8 Keypad | QWERTY Mapping |
| :---: | :---: |
| **1 2 3 C** | **1 2 3 4** |
| **4 5 6 D** | **Q W E R** |
| **7 8 9 E** | **A S D F** |
| **A 0 B F** | **Z X C V** |


## Build Instructions

### Prerequisites
* **C Compiler** (GCC, Clang, or MSVC) supporting C17 or later.
* **Make** (on windows)

### Building
1.clone the repository
2.`cd chip8-emulator`
2.`make`
3.`chip8-emulator.exe {your-chip8-rom}`
