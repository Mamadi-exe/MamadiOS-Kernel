// kernel/mem.c
#include "mem.h"
#include "kernel.h"
#include "utils.h"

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