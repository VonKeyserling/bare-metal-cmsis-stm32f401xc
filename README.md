# Bare-Metal CMSIS — STM32F401xC

A minimal bare-metal firmware template for the STM32F401xC microcontroller family, built with ARM GCC, CMSIS and GNU Make.

The project provides a lightweight starting point for embedded development using direct hardware access, without relying on high-level frameworks such as STM32 HAL or LL. The goal is to keep the firmware close to the hardware while maintaining a simple and reproducible build process.

## Overview

This project demonstrates the fundamentals of bare-metal development on ARM Cortex-M4 microcontrollers:

- Direct peripheral access through CMSIS.
- Register-level programming without STM32 HAL.
- Cross-compilation using `arm-none-eabi-gcc`.
- Custom memory layout using a linker script.
- Firmware generation using GNU Make.
- Flash programming through OpenOCD and ST-Link.

The current application is a minimal LED blink example, intended as a starting point for more advanced firmware development.

## Target Hardware

| Component            | Specification                 |
| :------------------- | :---------------------------- |
| **MCU family**       | STM32F401xC                   |
| **Reference device** | STM32F401CCU6                 |
| **Architecture**     | ARM Cortex-M4                 |
| **FPU**              | Single-precision hardware FPU |
| **Flash**            | 256 KB                        |
| **SRAM**             | 64 KB                         |
| **Example output**   | On-board LED                  |
| **LED GPIO**         | PC13                          |
| **LED logic**        | Active-low                    |

> **Note:** The memory configuration and compiler settings are currently configured for the STM32F401xC device class. Other STM32F4 variants may require changes to the linker script, device definitions and startup configuration.

## Project Structure

```text
.
├── include/        # Project header files
├── libs/           # CMSIS and supporting libraries
├── src/            # Application and firmware source files
├── build/          # Generated build artifacts
├── linker.ld       # Flash and SRAM memory layout
├── Makefile        # Build and flashing automation
├── .clangd         # Clangd configuration
├── .gitignore
└── LICENSE
```

## Requirements

The development environment requires the following tools:

| Tool                  | Purpose                              |
| :-------------------- | :----------------------------------- |
| **ARM GNU Toolchain** | Cross-compilation and linking        |
| **GNU Make**          | Build automation                     |
| **OpenOCD**           | Flash programming                    |
| **ST-Link**           | Hardware programming/debug interface |

On Debian or Ubuntu, the basic dependencies can be installed with:

```bash
sudo apt update

sudo apt install \
    gcc-arm-none-eabi \
    binutils-arm-none-eabi \
    make \
    openocd
```

A compatible ST-Link interface and its udev permissions must also be configured.

## Building

Clone the repository:

```bash
git clone https://github.com/VonKeyserling/bare-metal-cmsis-stm32f401xc.git

cd bare-metal-cmsis-stm32f401xc
```

Compile the firmware:

```bash
make
```

The generated artifacts are placed inside the `build/` directory:

```text
build/
├── firmware.elf
├── firmware.bin
├── memory.map
└── ...
```

### Available Make Targets

| Command      | Description                      |
| :----------- | :------------------------------- |
| `make`       | Compile and link the firmware    |
| `make clean` | Remove generated build artifacts |
| `make flash` | Program the MCU using OpenOCD    |
| `make reset` | Reset the target microcontroller |

## Flashing

Connect the ST-Link programmer to the target board and execute:

```bash
make flash
```

The Makefile uses OpenOCD with the following configurations:

- **Interface:** `interface/stlink.cfg`
- **Target:** `target/stm32f4x.cfg`

The flashing process programs the generated ELF firmware, verifies the result and resets the microcontroller.

To reset the target independently:

```bash
make reset
```

## Build Configuration

The project uses a custom `Makefile` with explicit ARM Cortex-M4 compilation settings.

### Compiler Configuration

The main compiler flags include:

```makefile
-mcpu=cortex-m4
-mthumb
-mfpu=fpv4-sp-d16
-mfloat-abi=hard
-std=gnu11
```

Additional flags enable:

- Debug information.
- Compiler warnings.
- Low-level optimization suitable for development.
- Function and data section separation.
- Automatic dependency generation.

### Linker Script

The `linker.ld` file defines the microcontroller memory layout:

| Memory region | Start address | Size   |
| :------------ | :------------ | :----- |
| **Flash**     | `0x08000000`  | 256 KB |
| **SRAM**      | `0x20000000`  | 64 KB  |

It also defines the placement of:

- Interrupt vector table.
- Program code (`.text`).
- Read-only data (`.rodata`).
- Initialized variables (`.data`).
- Uninitialized variables (`.bss`).
- Stack reservation.

This provides explicit control over how the firmware is mapped into the MCU memory.

## Development Philosophy

This project intentionally avoids hardware abstraction frameworks. Instead, it focuses on:

- Understanding the ARM Cortex-M execution environment.
- Working directly with peripheral registers.
- Learning the CMSIS programming model.
- Understanding startup and linker configuration.
- Controlling the firmware build and memory layout.

It is intended primarily for learning, experimentation and as a foundation for custom embedded firmware.

## License

This project is distributed under the GNU General Public License v3.0 (GPL-3.0). See `LICENSE` for details.
