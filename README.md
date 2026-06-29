# KexOS

A minimal and fast operating system for i386 architecture.

## Features

- GDT (Global Descriptor Table)
- IDT (Interrupt Descriptor Table)
- PIC (Programmable Interrupt Controller)
- VGA text mode output (80x25)

## Requirements

- Clang
- Ld.lld
- Nasm
- Grub-mkrescue
- Qemu for i386

## Build

```bash
make
```

## Run

```bash
make run
```

## Project Structure

```
KexOS/
├── kernel     # Kernel source
├── boot/      # Boot Files
└── bin/       # Compiled objects
```

## Clean

```bash
make clean
```

