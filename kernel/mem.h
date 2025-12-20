// kernel/mem.h
#ifndef MEM_H
#define MEM_H

#include <stdint.h>

// Helper function to print a decimal number
// void kprint_dec(uint32_t n);

// Main function to display memory info
void mem_print_info(uint32_t magic, uint32_t mbi_addr);

#endif