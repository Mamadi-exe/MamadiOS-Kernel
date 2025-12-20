// kernel/kheap.c
#include "kheap.h"
#include "kernel.h" // For kprint
#include "utils.h"  // For memcpy

// Pointer to the start of the heap linked list
static heap_block_t* heap_start = NULL;

void init_kheap() {
    // 1. Wipe the memory clean FIRST
    memset((void*)KHEAP_START, 0, KHEAP_INITIAL_SIZE);

    // 2. NOW write the header information
    // If you swapped these steps, memset would erase these values!
    heap_start = (heap_block_t*)KHEAP_START;
    heap_start->is_free = 1;
    heap_start->size = KHEAP_INITIAL_SIZE - sizeof(heap_block_t);
    heap_start->next = NULL;
    heap_start->prev = NULL;

    kprint("Kernel Heap Initialized.\n", 0x0A);
}

void* kmalloc(size_t size) {
    if (size == 0) return NULL;

    // 1. Traverse the linked list (First-Fit strategy)
    heap_block_t* current = heap_start;
    while (current != NULL) {
        // Find a block that is free and large enough
        if (current->is_free && current->size >= size) {
            
            // 2. Check if we can split the block
            // Split if the remaining size is enough for another block header + 1 byte of data
            if (current->size > size + sizeof(heap_block_t) + 1) {
                
                // Calculate the address of the new, smaller free block
                heap_block_t* new_free_block = (heap_block_t*)((uint8_t*)(current + 1) + size);
                
                // Initialize the new free block
                new_free_block->is_free = 1;
                new_free_block->size = current->size - size - sizeof(heap_block_t);
                
                // Update the linked list pointers
                new_free_block->next = current->next;
                new_free_block->prev = current;
                
                if (current->next != NULL) {
                    current->next->prev = new_free_block;
                }
                current->next = new_free_block;
                
                // Update the current block's info (it is now used)
                current->size = size;
            }

            // 3. Mark the block as used and return the data pointer
            current->is_free = 0;
            // Return the address *after* the header
            return (void*)(current + 1); 
        }
        current = current->next;
    }
    
    // Failure: No block large enough found (Heap needs to be expanded here, but we skip that for now)
    kprint("KHEAP: Out of memory!\n", 0x4F);
    return NULL;
}

void kfree(void* p) {
    if (p == NULL) return;

    // 1. Get the block header address from the data pointer
    heap_block_t* block = (heap_block_t*)((uint8_t*)p - sizeof(heap_block_t));
    block->is_free = 1;

    // 2. Coalesce (Merge) with the next block if it is also free
    if (block->next != NULL && block->next->is_free) {
        // Merge block and block->next
        block->size += block->next->size + sizeof(heap_block_t);
        block->next = block->next->next;
        if (block->next != NULL) {
            block->next->prev = block;
        }
    }

    // 3. Coalesce (Merge) with the previous block if it is also free
    if (block->prev != NULL && block->prev->is_free) {
        // Merge block->prev and block
        block->prev->size += block->size + sizeof(heap_block_t);
        block->prev->next = block->next;
        if (block->next != NULL) {
            block->next->prev = block->prev;
        }
    }
}