# 🌟 MamadiOS v1.1: The "Persistence" Update 🌟

> **"Writing an OS is like building a house from the atoms up. Every character on the screen, every byte saved to memory, is a victory."**

MamadiOS is a labor-of-love 32-bit x86 Operating System kernel built from absolute scratch. Version 1.1 marks a massive leap forward—moving beyond simple hardware info into the world of **File Systems** and **User Applications**. 

We don't just talk to the hardware anymore; we manage data, handle complex keyboard states, and provide a real workspace for the user.

---

## 🚀 What's New in v1.1?

### 📁 Virtual File System (VFS) & RAM Disk
We implemented a custom **Virtual File System** layer. This allows the kernel to treat different hardware (like a RAM disk) as a collection of files using a unified interface.
* **Persistence:** Create, read, and delete files dynamically in memory.
* **Dynamic Writing:** Real-time memory management allows files to expand as you type, powered by our custom heap allocator.
* **Architecture:** Uses a function-pointer based node system (`read_fs`, `write_fs`, `finddir_fs`) similar to Unix vnodes.

### 📝 The MamadiOS Text Editor
A fully functional, event-driven text editor built directly into the kernel shell.
* **Interactive Editing:** Load existing files, modify them in real-time, and save them back to the VFS.
* **VGA Manipulation:** Direct video memory access at `0xB8000` for smooth typing and manual backspace handling.
* **Mode Switching:** The kernel now supports execution states, switching between `Shell Mode` and `Editor Mode` to route keyboard interrupts to the active application.

### ⌨️ Advanced Keyboard Logic
* **Shift Key Support:** Implemented "Shift" state tracking. By detecting both **Make** (press) and **Break** (release) scancodes, we now support capital letters and symbols.
* **Full Symbol Set:** Support for symbols like `!`, `@`, `<`, `>`, and `?`—essential for future shell scripting and command redirection.

---

## ✨ Feature Map

| Feature | Status | Technical Depth |
| :--- | :--- | :--- |
| **Custom Editor** | ✅ **New** | Event-driven, manual VGA clearing, Buffer-to-VFS synchronization. |
| **RAM Disk** | ✅ **New** | Linked-list file structure, dynamic memory via `kmalloc`. |
| **VFS Wrapper** | ✅ **New** | Driver-agnostic architecture using function pointers. |
| **Keyboard** | 🆙 **Improved** | Shift-state tracking and 128-key scancode mapping. |
| **CLI Shell** | 🆙 **Improved** | Better buffer handling and experimental `echo >` redirection. |

### 🛠️ Updated Command List

| Command | Description |
| :--- | :--- |
| `ls` | Lists every file currently living in the RAM Disk. |
| `touch [file]` | Creates a brand new, empty file entry in the VFS. |
| `edit [file]` | **The Flagship:** Opens the text editor to write or modify data. |
| `cat [file]` | Streams file contents directly to the VGA console. |
| `rm [file]` | Deletes a file and frees its associated memory blocks. |
| `echo [text] > [file]` | Basic output redirection to create files from the CLI. |



---

## 🏗️ Architecture & Technical Passion

MamadiOS v1.1 isn't just code; it's a deep dive into how computers *actually* work.
* **Memory Management:** Every file you create in the editor is a testament to our custom heap allocator (`kheap`) working behind the scenes.
* **Interrupt Magic:** We are intercepting raw signals from the 8042 Keyboard Controller and translating them into meaningful ASCII logic through the IDT.
* **The VGA Buffer:** We skip the BIOS and write directly to the video memory buffer, managing our own cursor tracking and screen scrolling.

## 🛠️ Build and Run Instructions

To build and run MamadiOS, you need **GCC (i686-elf)**, **NASM**, and **QEMU**.

```bash
# 1. Clean and Rebuild the kernel
make clean
make all

# 2. Fire up the OS in QEMU
make run 
# Press Ctrl+A, then X to exit QEMU

📬 A Note from the Developer
MamadiOS is a journey through the "Bare Metal." It’s about taking control of the CPU and telling it exactly what to do. Version 1.1 is a huge step toward a "real" OS environment. Next stop: Multitasking and Memory Protection!
