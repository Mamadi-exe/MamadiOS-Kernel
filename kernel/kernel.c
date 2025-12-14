/* kernel.c */
#include "kernel.h" // Assuming you added this in a previous step
#include "keyboard.h" // If present
#include "idt.h" // If present

// !!! ADD THIS LINE !!!
#include <stdint.h>

extern void init_interrupts();

extern void start_shell(); // Declare the new function

uint32_t kernel_magic = 0;
uint32_t kernel_mbi_addr = 0;

/* VGA Video Memory starts at this address */
volatile char* video_memory = (volatile char*)0xb8000;

/* Helper to calculate screen position */
unsigned int current_loc = 0;

void clear_screen() {
    int i = 0;
    while (i < 80 * 25 * 2) {
        video_memory[i] = ' ';      /* Space character */
        video_memory[i+1] = 0x07;   /* Light grey on black */
        i += 2;
    }
    current_loc = 0;
}

// Function to force a system reboot using the keyboard controller
void reboot_system() {
    uint8_t good = 0x02;
    // Wait for the input buffer to be empty
    while (inb(0x64) & 0x02) {
        // Spin lock
    }
    // Pulse the CPU reset line
    outb(0x64, 0xFE); 
    
    // Loop forever if the reboot fails (safety measure)
    while (1) {
        __asm__ volatile("hlt");
    }
}

// We need these I/O functions to talk to the VGA Controller
extern void outb(uint16_t port, uint8_t val);

// Updates the hardware cursor to the exact character position
void update_cursor_pos(uint16_t pos) {
    // Send high byte (bits 8-15) of position to VGA Controller
    outb(0x3D4, 0x0E); // Command: High Cursor Byte Register
    outb(0x3D5, (uint8_t)((pos >> 8) & 0xFF));

    // Send low byte (bits 0-7) of position to VGA Controller
    outb(0x3D4, 0x0F); // Command: Low Cursor Byte Register
    outb(0x3D5, (uint8_t)(pos & 0xFF));
}

// Modify your existing update_cursor() to use the new function
void update_cursor() {
    // current_loc is a byte offset, so we divide by 2 for character position.
    update_cursor_pos(current_loc / 2);
}

// // Ensure this is outside the function (Global Variable)
// unsigned int current_loc = 0; 

void kprint(const char* str, int color) {
    unsigned int i = 0;
    while (str[i] != '\0') {
        if (str[i] == '\n') {
            // ... (rest of new line logic)
            unsigned int line_size = 160;
            current_loc = current_loc + (line_size - (current_loc % line_size));
        } else {
            video_memory[current_loc] = str[i];
            video_memory[current_loc+1] = color;
            current_loc += 2; 
        }
        i++;
    }
    
    // !!! NEW CRITICAL LINE !!!
    update_cursor(); // <-- Tell the hardware to move the flashing cursor
}

void kernel_main(uint32_t magic, uint32_t mbi_addr) {

    kernel_magic = magic;
    kernel_mbi_addr = mbi_addr;
    
    clear_screen();

    init_interrupts(); // <--- Initialize keyboard and IDT


    /* Colors: 0x0A = Light Green, 0x0B = Cyan, 0x0C = Red, 0x0E = Yellow */
    
    /* 1. COOL BOOT ANIMATION (Fake Delay Loop) */
    kprint("Booting MamadiOS...\n", 0x07);
    for(int i=0; i<100000000; i++) {} /* Poor man's sleep */
    
    clear_screen();


    /* 2. THE LOGO */
    kprint("  __  __                         _ _  ___  ____  \n", 0x0B);
    kprint(" |  \\/  | __ _ _ __ ___   __ _  | (_)/ _ \\/ ___| \n", 0x0B);
    kprint(" | |\\/| |/ _` | '_ ` _ \\ / _` |/ _` | | | \\___ \\ \n", 0x0B);
    kprint(" | |  | | (_| | | | | | | (_| | (_| | | |_| |__) |\n", 0x0B);
    kprint(" |_|  |_|\\__,_|_| |_| |_|\\__,_|\\__,_|_|\\___/____/ \n", 0x0B);
    kprint("\n", 0x07);
    kprint("       Welcome to MamadiOS v1.0 Kernel Mode\n", 0x0E);
    kprint("--------------------------------------------------\n\n", 0x07);

    kprint("Type 'help' and press Enter to begin.\n", 0x07);

    // !!! NEW: Start the command line interface !!!
    start_shell(); 
    
    // Enable Interrupts and Loop
    __asm__ volatile ("sti"); 
    while(1) {
        __asm__ volatile ("hlt"); 
    }
}