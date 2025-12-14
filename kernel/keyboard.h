// keyboard.h
#ifndef KEYBOARD_H
#define KEYBOARD_H

#include <stdint.h>

void keyboard_handler_c();
uint8_t get_key_char(uint8_t scancode);

#endif