// kernel/paging.c
#include "paging.h"
#include "kernel.h"

extern void outb(uint16_t port, uint8_t val);

// --- Global Paging Structures ---

page_directory_t kernel_page_directory __attribute__((aligned(4096))); 

// Table 1: Maps 0MB - 4MB (Kernel Code)
page_table_t first_page_table __attribute__((aligned(4096)));

// Table 2: Maps 4MB - 8MB (Kernel Heap) <--- NEW
page_table_t second_page_table __attribute__((aligned(4096)));


// --- Setup Functions ---

void initialize_paging() {
    kprint("Initializing Paging...\n", 0x0A);

    // 1. Setup the First Page Table (0MB to 4MB)
    // Identity map: Virtual 0->4MB = Physical 0->4MB
    for (uint32_t i = 0; i < NUM_PAGE_ENTRIES; i++) {
        uint32_t physical_address = i * PAGE_SIZE;
        first_page_table[i] = physical_address | PAGE_PRESENT | PAGE_RW | PAGE_US;
    }

    // 2. Setup the Second Page Table (4MB to 8MB) <--- NEW BLOCK
    // Identity map: Virtual 4->8MB = Physical 4->8MB
    for (uint32_t i = 0; i < NUM_PAGE_ENTRIES; i++) {
        // Calculate physical address starting at 4MB offset
        // 0x400000 = 4MB
        uint32_t physical_address = (i * PAGE_SIZE) + 0x400000;
        second_page_table[i] = physical_address | PAGE_PRESENT | PAGE_RW | PAGE_US;
    }

    // 3. Setup the Page Directory
    // Register Entry 0 (0-4MB)
    kernel_page_directory[0] = (uint32_t)first_page_table | PAGE_PRESENT | PAGE_RW | PAGE_US;
    
    // Register Entry 1 (4-8MB) <--- NEW ENTRY
    kernel_page_directory[1] = (uint32_t)second_page_table | PAGE_PRESENT | PAGE_RW | PAGE_US;

    // Ensure the rest are empty
    for (int i = 2; i < NUM_PAGE_ENTRIES; i++) {
        kernel_page_directory[i] = 0;
    }

    kprint("Paging setup complete. Ready to enable.\n", 0x0A);
}

void enable_paging() {
    // Load CR3
    __asm__ volatile("mov %0, %%cr3":: "r"(&kernel_page_directory));

    // Enable Paging in CR0
    uint32_t cr0;
    __asm__ volatile("mov %%cr0, %0": "=r"(cr0));
    cr0 |= 0x80000000; 
    __asm__ volatile("mov %0, %%cr0":: "r"(cr0));
    
    kprint("Paging enabled!\n", 0x0A);
}