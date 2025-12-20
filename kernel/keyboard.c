// kernel/keyboard.c
#include "keyboard.h"
#include "kernel.h"
#include "idt.h"
#include "shell.h" // NEW: Include shell header

#define KBD_DATA_PORT 0x60
volatile char last_char = 0;
extern void editor_handle_input(char c);
extern int os_mode;
int shift_pressed = 0;


// --- Helper: Convert Scancode to Hex String for Debugging ---
void print_hex(uint8_t n) {
    char *hex_chars = "0123456789ABCDEF";
    char msg[3];
    msg[0] = hex_chars[(n >> 4) & 0x0F]; // High nibble
    msg[1] = hex_chars[n & 0x0F];        // Low nibble
    msg[2] = '\0';
    kprint(msg, 0x0C); // Print in RED
}

// Simple US Keyboard Map
static unsigned char kbd_us[128] = {
    0,  27 , '1', '2', '3', '4', '5', '6', '7', '8', '9', '0', '-', '=', '\b',
    '\t', 'q', 'w', 'e', 'r', 't', 'y', 'u', 'i', 'o', 'p', '[', ']', '\n', 
    0, 'a', 's', 'd', 'f', 'g', 'h', 'j', 'k', 'l', ';', '\'', '`',   0, '\\',
    'z', 'x', 'c', 'v', 'b', 'n', 'm', ',', '.', '/',   0, 0, 0, ' ', 0
};
static unsigned char kbd_us_shifted[128] = {
    0,  27, '!', '@', '#', '$', '%', '^', '&', '*', '(', ')', '_', '+', '\b',
    '\t', 'Q', 'W', 'E', 'R', 'T', 'Y', 'U', 'I', 'O', 'P', '{', '}', '\n', 
    0, 'A', 'S', 'D', 'F', 'G', 'H', 'J', 'K', 'L', ':', '"', '~',   0, '|',
    'Z', 'X', 'C', 'V', 'B', 'N', 'M', '<', '>', '?',  0, 0, 0, ' ', 0
};

uint8_t get_key_char(uint8_t scancode) {
    if (scancode < 58) { // Only map basic keys for now
        return kbd_us[scancode];
    }
    return 0;
}

void keyboard_handler_c() {
    uint8_t scancode = inb(KBD_DATA_PORT);

    // Check for Shift PRESS (0x2A or 0x36)
    if (scancode == 0x2A || scancode == 0x36) {
        shift_pressed = 1;
    } 
    // Check for Shift RELEASE (Press code + 0x80)
    else if (scancode == 0xAA || scancode == 0xB6) {
        shift_pressed = 0;
    }
    if (!(scancode & 0x80)) {
        
        uint8_t key_char = get_key_char(scancode);
        if (shift_pressed) {
            key_char = kbd_us_shifted[scancode];
        } else {
            key_char = kbd_us[scancode];
        }
        
        if (key_char != 0) {
            if (os_mode == 1) {
                // If in Editor Mode, send to Editor
                editor_handle_input(key_char);
            } else {
                // If in Shell Mode, send to Shell
                shell_handle_input(key_char);
            }
        }
        //  else {
        //     // UNKNOWN KEY: Print the raw scancode in RED so we can see it works
        //     kprint("[", 0x07);
        //     print_hex(scancode);
        //     kprint("]", 0x07);
        // }
    }

    // Acknowledge the interrupt so the keyboard can send the next key
    pic_send_eoi(1);
}

