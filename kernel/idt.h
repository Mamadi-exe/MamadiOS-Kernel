// kernel/idt.h
#ifndef IDT_H
#define IDT_H

#include <stdint.h>

// Function declarations needed by other parts of the kernel
void init_interrupts();
void pic_send_eoi(uint8_t irq);

// For internal use, but good practice to include in case we need it
uint8_t inb(uint16_t port);
void outb(uint16_t port, uint8_t val);

#endif