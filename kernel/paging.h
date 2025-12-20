// kernel/paging.h
#ifndef PAGING_H
#define PAGING_H

#include <stdint.h>
#include <stdbool.h>

// --- Constants ---
// Size of a single page: 4KB
#define PAGE_SIZE 4096 
// Total entries in a Page Directory (PD) or Page Table (PT): 1024
#define NUM_PAGE_ENTRIES 1024 

// --- Paging Entry Structure (Flags) ---

// Bit 0: Present flag (P)
#define PAGE_PRESENT    0x01
// Bit 1: Read/Write flag (R/W)
#define PAGE_RW         0x02
// Bit 2: User/Supervisor flag (U/S)
#define PAGE_US         0x04

// --- Core Data Structures ---

// A Page Table (PT) is an array of 1024 32-bit entries.
// Each entry points to a 4KB physical page frame.
typedef uint32_t page_table_t[NUM_PAGE_ENTRIES];

// A Page Directory (PD) is an array of 1024 32-bit entries.
// Each entry points to a 4KB aligned Page Table.
typedef uint32_t page_directory_t[NUM_PAGE_ENTRIES];


// --- Global Declarations ---

// Our primary page directory, defined in paging.c
extern page_directory_t kernel_page_directory; 

void initialize_paging();
void enable_paging();

#endif