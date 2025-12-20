// kernel/shell.c

#include "shell.h"
#include "kernel.h"
#include "rtc.h"
#include "mem.h" 
#include "cpu.h"
#include "vfs.h"
#include "utils.h" 
#include "kheap.h" 
#include "initrd.h"

// Initialize global variables
char input_buffer[MAX_COMMAND_LENGTH] = {0};
int buffer_index = 0;

extern uint32_t kernel_magic; 
extern uint32_t kernel_mbi_addr;
extern void reboot_system(); // Declare new function from kernel.c
extern void put_char(char c, int color);
extern char get_char_blocking();
extern volatile char last_char;
extern int os_mode;
char editor_buffer[2048];
int editor_index = 0;
char current_filename[32];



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
    kprint("\n", 0x07); // New line before output

    // --- Process Commands ---
    if (strings_equal(input_buffer, "help")) {
        kprint("--- MamadiOS Commands ---\n", 0x0F);
        kprint("the time right now is : ", 0x07);
        rtc_print_datetime();
        kprint("clear  : Clears the screen.\n", 0x07);
        kprint("reboot : Reboots the system.\n", 0x07);
        kprint("cpu    : Displays processor vendor information.\n", 0x07);
        kprint("halt   : Stops the CPU (requires QEMU reset).\n", 0x07);
        kprint("mem    : Displays physical memory information.\n", 0x07);
        kprint("ls     : Lists files in the root directory.\n", 0x07);
        kprint("cat [f]: Displays contents of a file (e.g., cat test.txt).\n", 0x07);
        kprint("touch [f]: Creates an empty file (e.g., touch newfile.txt).\n", 0x07);
        kprint("rm [f] : Deletes a file (e.g., rm oldfile.txt).\n", 0x07);
        kprint("echo [text] > [f]: Saves text to a file (e.g., echo Hello > file.txt).\n", 0x07);
        kprint("edit [f]: Opens the simple text editor for a file (e.g., edit notes.txt).\n", 0x07);
    } 
    else if (strings_equal(input_buffer, "cpu")) {
        cpu_print_info();
    } 
    else if (strings_equal(input_buffer, "mem")) {
        mem_print_info(kernel_magic, kernel_mbi_addr);
    } 
    else if (strings_equal(input_buffer, "clear")) {
        clear_screen();
    } 
    else if (strings_equal(input_buffer, "reboot")) {
        kprint("Rebooting...", 0x0C);
        reboot_system();
    } 
    else if (strings_equal(input_buffer, "halt")) {
        kprint("Halting CPU. Use CTRL+A X to exit QEMU.", 0x0C);
        __asm__ volatile ("cli; hlt");
    } 
    else if (strings_equal(input_buffer, "ls")) {
        kprint("Files in /:\n", 0x0A);
        ramdisk_list_files();
    }
    else if (strncmp(input_buffer, "cat ", 4) == 0) {
        char* filename = input_buffer + 4; // Skip the "cat " part
        vfs_node_t* file = finddir_fs(fs_root, filename);

        if (file) {
            char buffer[512];
            uint32_t sz = read_fs(file, 0, file->length, (uint8_t*)buffer);
            buffer[sz] = '\0';
            kprint(buffer, 0x0B);
            kprint("\n", 0x07);
            // Clean up the temporary node created by finddir
            kfree(file); 
        } else {
            kprint("File not found.\n", 0x0C);
        }
    }
    else if (strncmp(input_buffer, "touch ", 6) == 0) {
        char* filename = input_buffer + 6;
        if (find_ram_file(filename)) {
            kprint("Error: File already exists.\n", 0x0C);
        } else {
            create_file(filename, ""); // Create an empty file
            kprint("File created.\n", 0x0A);
        }
    }

    // --- NEW: rm command (Remove file) ---
    else if (strncmp(input_buffer, "rm ", 3) == 0) {
        char* filename = input_buffer + 3;
        if (ramdisk_delete_file(filename)) {
            kprint("File removed.\n", 0x0A);
        } else {
            kprint("Error: Could not find file.\n", 0x0C);
        }
    }
    else if (strncmp(input_buffer, "echo ", 5) == 0) {
        char* command_args = input_buffer + 5;
        char* redirect_ptr = NULL;

        // Search for the '>' symbol in the input
        for (int i = 0; command_args[i] != '\0'; i++) {
            if (command_args[i] == '>') {
                redirect_ptr = &command_args[i];
                break;
            }
        }

        if (redirect_ptr) {
            // We found a '>', let's split the string
            *redirect_ptr = '\0'; // End the 'text' part here

            char* filename = redirect_ptr + 1;

            // Clean up leading spaces from filename (e.g., ">  file.txt")
            while (*filename == ' ') filename++;

            // Clean up trailing spaces from the text (e.g., "hello  >")
            int text_len = strlen(command_args);
            while (text_len > 0 && command_args[text_len - 1] == ' ') {
                command_args[text_len - 1] = '\0';
                text_len--;
            }

            // Save it!
            create_file(filename, command_args);
            kprint("Data saved to ", 0x0A);
            kprint(filename, 0x0F);
            kprint("\n", 0x07);
        } else {
            // No '>' found, just act like a normal echo
            kprint(command_args, 0x0F);
            kprint("\n", 0x07);
        }
    }
    else if (strncmp(input_buffer, "edit ", 5) == 0) {
        char* filename = input_buffer + 5;
        start_editor(filename);
    }
    // This "catch-all" must stay at the very bottom!
    else if (buffer_index > 0) {
        kprint("Error: Command '", 0x0C);
        kprint(input_buffer, 0x0C);
        kprint("' not found.\n", 0x0C);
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

void start_editor(char* filename) {
    os_mode = 1; // Switch to Editor Mode
    editor_index = 0;
    
    // Copy filename safely
    int i = 0;
    for(; i < 31 && filename[i] != '\0'; i++) {
        current_filename[i] = filename[i];
    }
    current_filename[i] = '\0';

    clear_screen();
    kprint("MamadiOS Editor - ", 0x70);
    kprint(current_filename, 0x70);
    kprint("\n(Press ESC to save & exit)\n\n", 0x07);

    // 1. Check if file exists
    vfs_node_t* file = finddir_fs(fs_root, current_filename);

    for(int j = 0; j < 2048; j++) editor_buffer[j] = 0;

    if (file) {
        // 2. Read file content into editor buffer
        // We limit read size to 2047 to leave room for null terminator
        uint32_t read_size = file->length;
        if (read_size > 2047) read_size = 2047;

        read_fs(file, 0, read_size, (uint8_t*)editor_buffer);
        
        editor_buffer[read_size] = '\0'; // Null terminate
        editor_index = read_size;        // Set cursor to end of text

        // 3. Print the existing text to the screen
        kprint(editor_buffer, 0x0F);
        
        kfree(file); // Clean up the file node
    } else {
        // New file, start empty
        editor_buffer[0] = '\0';
        editor_index = 0;
    }
}

// --- FIX 2: Manual Backspace Handling ---
void editor_handle_input(char c) {
    if (c == 27) { // ESC key (Save and Exit)
            editor_buffer[editor_index] = '\0';

        vfs_node_t* file = finddir_fs(fs_root, current_filename);
        if (file) {
            // Overwrite existing file
            write_fs(file, 0, editor_index, (uint8_t*)editor_buffer);
            kfree(file); // Don't forget to free the temp node!
        } else {
            // Create new file if it didn't exist
            create_file(current_filename, editor_buffer);
        }

        os_mode = 0;
        clear_screen();
        kprint("Saved and exiting...\n", 0x0A);
        print_prompt();
    }
    else if (c == '\b') { // Backspace
        if (editor_index > 0) {
            editor_index--; 
            editor_buffer[editor_index] = '\0'; // Remove from buffer

            if (current_loc > 0) {
                current_loc -= 2; // Move video pointer back 1 char (2 bytes)
                video_memory[current_loc] = ' ';      // Write a space to "erase"
                video_memory[current_loc + 1] = 0x07; // Normal color

                update_cursor_pos((uint16_t)(current_loc / 2)); 
            }
        }
    }
    else { // Normal character
        if (editor_index < 2048) {
            // Add to buffer
            editor_buffer[editor_index++] = c;
            
            // Print to screen
            // We use put_char here for normal letters, which works fine
            char s[2] = {c, '\0'};
            kprint(s, 0x0F);
        }
    }
}

void start_shell() {
    print_prompt();
    
    // Kernel main loop will handle the HLT instruction
}