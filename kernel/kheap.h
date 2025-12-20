// kernel/kheap.h
#ifndef KHEAP_H
#define KHEAP_H

#include <stdint.h>
#include <stddef.h> // for size_t

// --- Heap Definitions ---

// We will start the heap right after the kernel's initial 4MB identity map.
#define KHEAP_START         0x400000
#define KHEAP_INITIAL_SIZE  0x400000 // 4MB initial heap size (4098 KB)

// --- Heap Block Metadata ---

// Structure representing a block of memory in the heap
typedef struct heap_block {
    // A flag indicating if the block is free (1) or used (0)
    uint8_t is_free; 
    // The size of the data area following this header
    size_t size;         
    // Pointer to the next block in the heap linked list
    struct heap_block *next; 
    // Pointer to the previous block in the heap linked list
    struct heap_block *prev; 
} heap_block_t;


// --- Public Interface ---

void init_kheap();
void* kmalloc(size_t size);
void kfree(void* p);

#endif