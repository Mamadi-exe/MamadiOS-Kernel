// kernel/shell.c

#include "shell.h"
#include "kernel.h"
#include "rtc.h"
#include "mem.h" 
#include "cpu.h"
#include <stdint.h>

// Initialize global variables
char input_buffer[MAX_COMMAND_LENGTH] = {0};
int buffer_index = 0;

extern uint32_t kernel_magic; 
extern uint32_t kernel_mbi_addr;
extern void reboot_system(); // Declare new function from kernel.c

// --- Helper Functions ---

// Simple string comparison (since we don't have <string.h>)
bool strings_equal(const char* s1, const char* s2) {
    while (*s1 && (*s1 == *s2)) {
        s1++;
        s2++;
    }
    return (*s1 == *s2);
}

// Function to print the shell prompt
void print_prompt() {
    kprint("\nMamadiOS> ", 0x0A); // Light Green prompt
}

// --- Command Execution ---
void shell_process_command() {
    // Null-terminate the string before processing
    input_buffer[buffer_index] = '\0';
    
    kprint("\nExecuting: ", 0x07);
    kprint(input_buffer, 0x0E); // Echo command in yellow

    // --- Add your commands here! ---
    if (strings_equal(input_buffer, "help")) {
        kprint("\n--- MamadiOS Commands ---\n", 0x0F);
        kprint("the time right now is :", 0x07);
        rtc_print_datetime(); // NEW: Print RTC time
        kprint("clear  : Clears the screen.\n", 0x07);
        kprint("reboot : Reboots the system.\n", 0x07);
        kprint("cpu    : Displays processor vendor information.\n", 0x07);
        kprint("halt   : Stops the CPU (requires QEMU reset).\n", 0x07);
        kprint("mem    : Displays physical memory information.\n", 0x07);
    } else if (strings_equal(input_buffer, "cpu")) { // <--- NEW COMMAND
        cpu_print_info();
    } else if (strings_equal(input_buffer, "mem")) { // <--- NEW COMMAND
        mem_print_info(kernel_magic, kernel_mbi_addr); // Call the function
    } else if (strings_equal(input_buffer, "clear")) {
        clear_screen();
    } else if (strings_equal(input_buffer, "reboot")) {
        kprint("\nRebooting...", 0x0C);
        reboot_system();
        // We will implement the actual reboot function later
    } else if (strings_equal(input_buffer, "cpu")) {
        kprint("\nCPU Type: Generic x86 (Details not yet implemented).\n", 0x0B);
    } else if (strings_equal(input_buffer, "halt")) {
        kprint("\nHalting CPU. Use CTRL+A X to exit QEMU.", 0x0C);
        __asm__ volatile ("cli; hlt"); // Stops all interrupts and halts
    } else if (buffer_index > 0) {
        kprint("\nError: Command not found.", 0x0C);
    }
    
    
    // Reset buffer for next command
    buffer_index = 0;
    
    // Print the prompt for the next command
    print_prompt();
}

// --- Main Input Handler ---
void shell_handle_input(char key) {
    if (key == '\n') { // Enter key
        shell_process_command();
    } else if (key == '\b') { // Backspace
        if (buffer_index > 0) {
            
            buffer_index--; // Decrement shell buffer index
            
            // 1. Calculate the new software cursor position (byte offset)
            current_loc -= 2; 

            // 2. Erase the character in video memory by writing a space
            video_memory[current_loc] = ' '; 
            video_memory[current_loc + 1] = 0x0F; // Color byte (Optional but good practice)
            
            // 3. Update the hardware cursor to the new position (character offset)
            update_cursor_pos(current_loc / 2);
        }
    } else if (key >= ' ' && key <= '~' && buffer_index < MAX_COMMAND_LENGTH - 1) {
        // Standard printable character
        input_buffer[buffer_index++] = key;
        
        // Echo the character to the screen
        char s[2] = {key, '\0'};
        kprint(s, 0x0F);
    }
}

void start_shell() {
    print_prompt();
    
    // Kernel main loop will handle the HLT instruction
}