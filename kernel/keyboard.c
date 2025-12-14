// kernel/keyboard.c
#include "keyboard.h"
#include "kernel.h"
#include "idt.h"
#include "shell.h" // NEW: Include shell header

#define KBD_DATA_PORT 0x60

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

uint8_t get_key_char(uint8_t scancode) {
    if (scancode < 58) { // Only map basic keys for now
        return kbd_us[scancode];
    }
    return 0;
}

void keyboard_handler_c() {
    uint8_t scancode = inb(KBD_DATA_PORT);

    // If the top bit is set (e.g. 0x80), it means the key was RELEASED.
    // We only care about PRESSES (top bit is 0).
    if (!(scancode & 0x80)) {
        
        uint8_t key_char = get_key_char(scancode);
        
        if (key_char != 0) {
            // It's a known character, print it!
            // char s[2] = {key_char, '\0'};
            // kprint(s, 0x0F); // White text
            shell_handle_input(key_char);
        } else {
            // UNKNOWN KEY: Print the raw scancode in RED so we can see it works
            kprint("[", 0x07);
            print_hex(scancode);
            kprint("]", 0x07);
        }
    }

    // Acknowledge the interrupt so the keyboard can send the next key
    pic_send_eoi(1);
}
