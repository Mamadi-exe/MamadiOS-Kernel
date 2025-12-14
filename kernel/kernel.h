// kernel/kernel.h
#ifndef KERNEL_H
#define KERNEL_H

#include <stdint.h>

// Function declaration for the printing function
void kprint(const char* str, int color);
void update_cursor_pos(uint16_t pos);

// You can add other global kernel utilities here if needed
void clear_screen();

// !!! NEW LINE: Declare the global cursor position variable !!!
extern unsigned int current_loc;


#endif