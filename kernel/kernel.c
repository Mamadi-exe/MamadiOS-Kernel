/* kernel.c */
#include "kernel.h" 
#include "keyboard.h" 
#include "idt.h" 
#include "paging.h"
#include "kheap.h"
#include "task.h"
#include "vfs.h"
#include "initrd.h"
#include "utils.h"
#define VIDEO_ADDRESS 0xB8000
#define MAX_ROWS 25
#define MAX_COLS 80
#define WHITE_ON_BLACK 0x07

int cursor_x = 0;
int cursor_y = 0;



#include <stdint.h>

extern void init_interrupts();
extern void timer_callback();
extern void start_shell(); // Declare the new function

uint32_t kernel_magic = 0;
uint32_t kernel_mbi_addr = 0;
int os_mode = 0;

/* VGA Video Memory starts at this address */
volatile char* video_memory = (volatile char*)0xb8000;

/* Helper to calculate screen position */
unsigned int current_loc = 0;

// Size of one line (80 characters * 2 bytes/char)
#define LINE_SIZE 160 
// Total screen size minus one line
#define SCREEN_SIZE_LESS_ONE_LINE (24 * 80 * 2) 
// The total screen size (25 lines * 80 chars * 2 bytes/char)
#define MAX_VGA_OFFSET (25 * 80 * 2) 

void clear_screen() {
    int i = 0;
    while (i < 80 * 25 * 2) {
        video_memory[i] = ' ';      /* Space character */
        video_memory[i+1] = 0x07;   /* Light grey on black */
        i += 2;
    }
    current_loc = 0;
}

void task_a() {
    while(1) {
        kprint("A", 0x0F);
        timer_callback(); // Simulate timer interrupt to yield
    }
}

void task_b() {
    while(1) {
        kprint("B", 0x0B);
        timer_callback(); 
    }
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



void scroll_screen() {
    
    memcpy(
        (void*)video_memory, 
        (void*)(video_memory + LINE_SIZE), 
        SCREEN_SIZE_LESS_ONE_LINE
    );

    // Clear the very last line (Line 24)
    volatile char* last_line = video_memory + SCREEN_SIZE_LESS_ONE_LINE;
    for (int i = 0; i < LINE_SIZE; i += 2) {
        last_line[i] = ' ';      
        last_line[i + 1] = 0x07; 
    }

    // Set the print location to the start of the last line
    current_loc = SCREEN_SIZE_LESS_ONE_LINE;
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


void kprint(const char* str, int color) {
    unsigned int i = 0;
    while (str[i] != '\0') {
        // Handle Newline
        if (str[i] == '\n') {
            current_loc = current_loc + (LINE_SIZE - (current_loc % LINE_SIZE));
        } 
        // Handle Regular Character
        else {
            video_memory[current_loc] = str[i];
            video_memory[current_loc + 1] = color;
            current_loc += 2;
        }

        // SCROLL CHECK: If we hit or pass the end of the screen
        if (current_loc >= MAX_VGA_OFFSET) {
            scroll_screen();
        }
        i++;
    }
    
    // Move the blinking hardware cursor to the new position
    update_cursor();
}

// --- 3. Simple put_char (for single characters like backspace/typing) ---
void put_char(char c, int color) {
    char str[2] = {c, '\0'};
    kprint(str, color);
}

void kernel_main(uint32_t magic, uint32_t mbi_addr) {

    kernel_magic = magic;
    kernel_mbi_addr = mbi_addr;
    
    clear_screen();

    // 1. Initialize Paging FIRST (Memory Map)
    // We cannot do anything else until memory is mapped.
    initialize_paging();
    enable_paging();

    // 2. Initialize Heap (Dynamic Memory)
    // Must happen before creating tasks because tasks need kmalloc.
    init_kheap();

    fs_root = init_initrd();
    if (fs_root != NULL) {
        kprint("VFS Initialized. Root mounted.\n", 0x0A);
    } else {
        kprint("VFS Initialization Failed!\n", 0x0C);
    }

    // 3. Initialize Multitasking
    // Sets up the "Main" task and the ready queue.
    init_multitasking();

    // 4. Create Background Tasks
    // create_task(task_b);
    // create_task(task_a);

    // 5. Initialize Interrupts LAST
    // CRITICAL: Only turn on interrupts (STI) after tasks are created!
    // If you do this earlier, the Timer will fire and try to switch 
    // to a task that doesn't exist yet -> CRASH.
    init_interrupts();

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
    kprint("       Welcome to MamadiOS v1.1 Kernel Mode\n", 0x0E);
    kprint("--------------------------------------------------\n\n", 0x07);

    kprint("Type 'help' and press Enter to begin.\n", 0x07);
    
    start_shell(); 

    
    // Enable Interrupts and Loop
    // __asm__ volatile ("sti"); 
    while(1) {
        __asm__ volatile ("hlt"); 
    }
}