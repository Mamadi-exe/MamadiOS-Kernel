# Makefile (Adjusted for your folder structure)

# Object files
OBJS = boot/boot.o kernel/kernel.o kernel/idt.o kernel/keyboard.o kernel/shell.o kernel/rtc.o kernel/mem.o kernel/cpu.o kernel/cpu_asm.o kernel/paging.o kernel/kheap.o kernel/utils.o kernel/task_asm.o kernel/task.o kernel/vfs.o kernel/initrd.o

all: $(OBJS)
	ld -m elf_i386 -T linker.ld -o mamadios.bin $(OBJS)

boot/boot.o: boot/boot.asm
	nasm -f elf32 $< -o $@ 

kernel/kernel.o: kernel/kernel.c kernel/kernel.h kernel/keyboard.h # <-- ADDED kernel.h
	gcc -m32 -c $< -o $@ -fno-stack-protector

kernel/idt.o: kernel/idt.c kernel/idt.h # <-- ADDED idt.h
	gcc -m32 -c $< -o $@ -fno-stack-protector

kernel/keyboard.o: kernel/keyboard.c kernel/keyboard.h kernel/kernel.h kernel/idt.h # <-- ADDED idt.h
	gcc -m32 -c $< -o $@ -fno-stack-protector

kernel/shell.o: kernel/shell.c kernel/shell.h kernel/kernel.h
	gcc -m32 -c $< -o $@ -fno-stack-protector

kernel/rtc.o: kernel/rtc.c kernel/rtc.h kernel/kernel.h
	gcc -m32 -c $< -o $@ -fno-stack-protector

kernel/mem.o: kernel/mem.c kernel/mem.h kernel/kernel.h
	gcc -m32 -c $< -o $@ -fno-stack-protector

kernel/cpu.o: kernel/cpu.c kernel/cpu.h kernel/kernel.h
	gcc -m32 -c $< -o $@ -fno-stack-protector

kernel/paging.o: kernel/paging.c kernel/paging.h kernel/kernel.h
	gcc -m32 -c $< -o $@ -fno-stack-protector

kernel/kheap.o: kernel/kheap.c kernel/kheap.h kernel/kernel.h
	gcc -m32 -c $< -o $@ -fno-stack-protector

kernel/utils.o: kernel/utils.c kernel/utils.h kernel/kernel.h
	gcc -m32 -c $< -o $@ -fno-stack-protector

kernel/cpu_asm.o: kernel/cpu_asm.s
	nasm -f elf32 $< -o $@

kernel/task_asm.o: kernel/task_asm.s
	nasm -f elf32 $< -o $@

kernel/task.o: kernel/task.c kernel/task.h kernel/kheap.h kernel/utils.h
	gcc -m32 -c $< -o $@ -fno-stack-protector

kernel/vfs.o: kernel/vfs.c kernel/vfs.h kernel/kernel.h
	gcc -m32 -c $< -o $@ -fno-stack-protector

kernel/initrd.o: kernel/initrd.c kernel/initrd.h kernel/vfs.h kernel/kernel.h
	gcc -m32 -c $< -o $@ -fno-stack-protector

run: all
	qemu-system-i386 -kernel mamadios.bin

clean:
	rm -f $(OBJS) mamadios.bin