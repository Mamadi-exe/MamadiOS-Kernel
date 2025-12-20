// idt.c

#include <stdint.h>
#include "keyboard.h" // For the keyboard handler function name

// --- External Functions (Defined in Assembly) ---
extern void keyboard_handler_asm(void);

extern void timer_handler_asm(void);

// --- PIC Ports ---
#define PIC1_COMMAND    0x20
#define PIC1_DATA       0x21
#define PIC2_COMMAND    0xA0
#define PIC2_DATA       0xA1

// --- IDT Structure ---
struct idt_entry {
    uint16_t base_low;
    uint16_t selector;
    uint8_t  zero;
    uint8_t  flags;
    uint16_t base_high;
} __attribute__((packed));

struct idt_ptr {
    uint16_t limit;
    uint32_t base;
} __attribute__((packed));

struct idt_entry idt[256];
struct idt_ptr idt_ptr;

// --- I/O Utility Functions ---
// Removed static inline keyword so the linker can find these functions
void outb(uint16_t port, uint8_t val) {
    __asm__ volatile ("outb %0, %1" : : "a"(val), "Nd"(port));
}

uint8_t inb(uint16_t port) {
    uint8_t ret;
    __asm__ volatile ("inb %1, %0" : "=a"(ret) : "Nd"(port));
    return ret;
}

// --- IDT Functions ---
void idt_set_gate(uint8_t num, uint32_t base, uint16_t sel, uint8_t flags) {
    idt[num].base_low  = (base & 0xFFFF);
    idt[num].base_high = (base >> 16) & 0xFFFF;
    idt[num].selector  = sel;
    idt[num].zero      = 0;
    idt[num].flags     = flags;
}

void idt_install() {
    idt_ptr.limit = (sizeof(struct idt_entry) * 256) - 1;
    idt_ptr.base = (uint32_t)&idt;

    // 1. Initialize all gates to a default state
    for (int i = 0; i < 256; i++) {
        idt_set_gate(i, 0, 0x08, 0x8E); 
    }

    // 2. Set specific handlers (MOVE YOUR ERROR-CAUSING LINE HERE)
    // IRQ 0 is the Timer (maps to IDT 32)
    idt_set_gate(32, (uint32_t)timer_handler_asm, 0x08, 0x8E);

    // IRQ 1 is the Keyboard (maps to IDT 33)
    idt_set_gate(33, (uint32_t)keyboard_handler_asm, 0x08, 0x8E);

    // 3. Load the IDT
    __asm__ volatile ("lidt (%0)" : : "r" (&idt_ptr));
}

// --- PIC Functions ---
void pic_remap(int offset1, int offset2) {
    // Start initialization (ICW1)
    outb(PIC1_COMMAND, 0x11);
    outb(PIC2_COMMAND, 0x11);
    
    // Set offsets (ICW2): IRQs 0-7 map to 0x20-0x27, 8-15 map to 0x28-0x2F
    outb(PIC1_DATA, offset1); // 0x20 (32) for Master
    outb(PIC2_DATA, offset2); // 0x28 (40) for Slave
    
    // Tell Master there is a Slave at IRQ2 (ICW3)
    outb(PIC1_DATA, 0x04);
    outb(PIC2_DATA, 0x02);
    
    // Set 8086 mode (ICW4)
    outb(PIC1_DATA, 0x01);
    outb(PIC2_DATA, 0x01);

    // Mask all interrupts by default
    outb(PIC1_DATA, 0xFF);
    outb(PIC2_DATA, 0xFF);
}

void irq_set_mask(uint8_t irqline) {
    uint16_t port;
    uint8_t value;
 
    if(irqline < 8) {
        port = PIC1_DATA;
    } else {
        port = PIC2_DATA;
        irqline -= 8;
    }
    value = inb(port) | (1 << irqline);
    outb(port, value);        
}

void irq_clear_mask(uint8_t irqline) {
    uint16_t port;
    uint8_t value;
 
    if(irqline < 8) {
        port = PIC1_DATA;
    } else {
        port = PIC2_DATA;
        irqline -= 8;
    }
    value = inb(port) & ~(1 << irqline);
    outb(port, value);        
}


void init_interrupts() {
    pic_remap(0x20, 0x28); 
    idt_install();
    
    irq_clear_mask(0); // Enable Timer Interrupt (IRQ 0)
    irq_clear_mask(1); // Enable Keyboard Interrupt (IRQ 1)
    
    __asm__ volatile ("sti"); // Enable interrupts
}

// Mandatory interrupt acknowledge function
void pic_send_eoi(uint8_t irq) {
    if(irq >= 8) {
        outb(PIC2_COMMAND, 0x20); // EOI to Slave
    }
    outb(PIC1_COMMAND, 0x20); // EOI to Master
}