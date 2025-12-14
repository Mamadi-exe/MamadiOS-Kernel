# 🌟 MamadiOS v1.0 Kernel Mode 🌟

MamadiOS is a basic 32-bit x86 Operating System kernel developed from scratch. It features a simple Command Line Interface (CLI), memory management initialization, interrupt handling, and hardware interaction with the Real-Time Clock (RTC) and CPUID instructions.

This project was built to explore the fundamentals of operating system architecture, including assembly-language interaction, bare-metal C programming, and hardware port I/O.

## ✨ Features Implemented

* **Custom Kernel:** Written primarily in C, compiled for 32-bit protected mode.
* **Bootstrapping:** Uses a custom boot sector approach to transition the CPU to 32-bit mode.
* **Hardware Interruption:** Functional Interrupt Descriptor Table (IDT) and Keyboard Driver.
* **CLI Shell:** A command-line interface that processes user input, supporting backspace.

### Implemented Commands

| Command | Description | Implementation Detail |
| :--- | :--- | :--- |
| `help` | Lists all available commands. | CLI Shell Logic |
| `clear` | Clears the entire VGA console screen. | VGA Memory Access |
| `reboot` | Forces a hardware reboot of the system. | Keyboard Controller Port I/O (0x64) |
| `mem` | Displays available physical memory. | Placeholder reading, preparing for Multiboot Info Structure parsing. |
| `time` | Reads and displays the current date and time. | Real-Time Clock (RTC) Port I/O (0x70/0x71) |
| `cpu` | Displays the processor vendor ID. | **New!** Uses the low-level `CPUID` assembly instruction. |

## 🛠️ Build and Run Instructions

To build and run MamadiOS, you must have the following tools installed:

* **GCC** (for 32-bit cross-compilation: `gcc-i686-elf` or similar setup)
* **NASM** (The Netwide Assembler)
* **GNU Make**
* **QEMU** (System Emulator)

Execute the following commands from the root directory:

```bash
# 1. Compile and Link the Kernel
make all

# 2. Run in the QEMU Emulator
make run 
# Press Ctrl+A, then X to exit QEMU