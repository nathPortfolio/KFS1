# KFS1

### PREVIOUS SET UP

sudo apt update

sudo apt install build-essential nasa gcc grub2 xorriso qemu-system-x86 grub-pc-bin

sudo apt install gcci-multilib

### COMMANDS TO RUN MANDATORY

make

make iso

make run

### COMMANDS TO RUN BONUS

make bonus

make iso_bonus

make run_bonus

---

## Overview

KFS1 is a small freestanding 32-bit kernel project built with `gcc`, `nasm`, `ld`, and GRUB.

The repository contains two build targets:

- Mandatory: boots into a minimal kernel that initializes VGA output and prints `42` on screen.
- Bonus: boots into a richer demo with scrolling, colored text, cursor handling, keyboard input, and screen switching with `Alt+1`, `Alt+2`, and `Alt+3`.

## Requirements

Install the tools needed to build and run the project on Linux:

```bash
sudo apt update
sudo apt install build-essential gcc-multilib nasm grub2 xorriso qemu-system-x86 grub-pc-bin
```

If your distribution uses different package names, install the equivalents for:

- a C compiler toolchain
- NASM
- GRUB utilities
- Xorriso
- QEMU for x86

## Project Structure

- `Mandatory/` contains the minimal kernel, boot code, and VGA driver.
- `Bonus/` contains the extended kernel plus the extra drivers for colors, keyboard input, scrolling, printing, and virtual screens.
- `linker.ld` is the linker script used to build the kernel.
- `Makefile` defines the build, ISO generation, and run targets.

## Build and Run

### Mandatory version

```bash
make
make iso
make run
```

### Bonus version

```bash
make bonus
make iso_bonus
make run_bonus
```

## Available Targets

- `make` builds the mandatory kernel binary.
- `make iso` creates `kfs1.iso`.
- `make run` boots the mandatory ISO in QEMU.
- `make bonus` builds the bonus kernel binary.
- `make iso_bonus` creates `kfs1_bonus.iso`.
- `make run_bonus` boots the bonus ISO in QEMU.
- `make clean` removes object files, kernel binaries, and the temporary `iso/` directory.
- `make fclean` removes every generated file, including the ISO images.
- `make re` rebuilds the mandatory version from scratch.
- `make re_bonus` rebuilds the bonus version from scratch.

## Notes

- The project is freestanding, so it does not use the standard C library.
- The bonus demo is interactive and waits for keyboard input after the startup screens.
- If `make iso` or `make run` fails, verify that GRUB and QEMU are installed correctly and that 32-bit support packages are available on your system.