// kernel/mem.c
#include "mem.h"
#include "kernel.h"

// --- Helper: Print Decimal Number ---
// This function converts a 32-bit unsigned integer to a string and prints it.
void kprint_dec(uint32_t n) {
    if (n == 0) {
        kprint("0", 0x0F);
        return;
    }
    
    // Max 10 digits for 32-bit int, plus null terminator
    char buffer[12]; 
    int i = 10;
    buffer[11] = '\0';
    
    uint32_t temp_n = n;
    
    // Convert digits to characters (in reverse order)
    while (temp_n != 0) {
        buffer[i] = (temp_n % 10) + '0';
        temp_n /= 10;
        i--;
    }
    kprint(&buffer[i + 1], 0x0F);
}


// --- Main Memory Command ---
void mem_print_info(uint32_t magic, uint32_t mbi_addr) {
    kprint("\n--- Memory Information ---\n", 0x0E);
    
    // Placeholder: QEMU's default RAM is usually 16MB unless specified otherwise.
    uint32_t total_mb = 16; 
    
    kprint("Total Physical RAM: ", 0x07);
    kprint_dec(total_mb);
    kprint(" MB (", 0x07);
    kprint_dec(total_mb * 1024);
    kprint(" KB)\n", 0x07);
    
    kprint("Kernel is loaded in the first megabyte.\n", 0x07);

    // Later, we will use 'magic' and 'mbi_addr' to read the true memory map.
}