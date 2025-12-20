#include "initrd.h"
#include "kheap.h"
#include "utils.h"
#include "vfs.h"

extern void kprint(char* message, int color);

// Structure for a file stored in RAM
typedef struct ram_file {
    char name[128];
    uint8_t* data;
    uint32_t size;
    struct ram_file* next;
} ram_file_t;

static ram_file_t* ram_files_head = NULL;
vfs_node_t* root_node;

// --- Helper: Find a RAM file by name ---
ram_file_t* find_ram_file(char* name) {
    ram_file_t* curr = ram_files_head;
    while (curr) {
        if (strcmp(curr->name, name) == 0) return curr;
        curr = curr->next;
    }
    return NULL;
}

// --- VFS Read Implementation ---
uint32_t ramdisk_read(vfs_node_t* node, uint32_t offset, uint32_t size, uint8_t* buffer) {
    ram_file_t* file = (ram_file_t*)node->ptr;
    if (!file || offset >= file->size) return 0;
    if (offset + size > file->size) size = file->size - offset;

    memcpy(buffer, file->data + offset, size);
    return size;
}

vfs_node_t* ramdisk_finddir(vfs_node_t* node, char* name) {
    ram_file_t* file = find_ram_file(name);
    if (!file) return NULL;

    vfs_node_t* res = (vfs_node_t*)kmalloc(sizeof(vfs_node_t));
    strcpy(res->name, file->name);
    res->length = file->size;
    res->flags = FS_FILE;
    res->ptr = (struct vfs_node*)file; // This points to our ram_file_t
    
    // Connect the function pointers
    res->read = &ramdisk_read;
    res->write = &initrd_write;  // THIS WAS MISSING
    return res;
}

// --- Updated Write Implementation ---
uint32_t initrd_write(vfs_node_t* node, uint32_t offset, uint32_t size, uint8_t* buffer) {
    ram_file_t* file = (ram_file_t*)node->ptr;
    
    if (file) {
        // If the new content is bigger than the old data, we need more memory
        if (offset + size > file->size) {
            // Very simple realloc: free old, get new
            uint8_t* new_data = (uint8_t*)kmalloc(offset + size);
            // Copy old data over first
            memcpy(new_data, file->data, file->size);
            kfree(file->data);
            file->data = new_data;
            file->size = offset + size;
        }

        // Copy the actual text into the file's data buffer
        memcpy(file->data + offset, buffer, size);
        
        // Update the VFS node length so the OS knows the file grew
        node->length = file->size;
        
        return size;
    }
    return 0;
}

// --- NEW: Function to Create a File in RAM ---
void create_file(char* name, char* contents) {
    ram_file_t* new_f = (ram_file_t*)kmalloc(sizeof(ram_file_t));
    strcpy(new_f->name, name);
    new_f->size = strlen(contents);
    new_f->data = (uint8_t*)kmalloc(new_f->size);
    memcpy(new_f->data, (uint8_t*)contents, new_f->size);
    
    new_f->next = ram_files_head;
    ram_files_head = new_f;
}

vfs_node_t* init_initrd() {
    root_node = (vfs_node_t*)kmalloc(sizeof(vfs_node_t));
    strcpy(root_node->name, "root");
    root_node->flags = FS_DIRECTORY;
    root_node->finddir = &ramdisk_finddir;

    // Create some default files
    create_file("test.txt", "This is a dynamic RAM file!\n");
    create_file("hello.txt", "Welcome to MamadiOS VFS system.\n");

    return root_node;
}

void ramdisk_list_files() {
    ram_file_t* curr = ram_files_head;
    while (curr) {
        kprint(" - ", 0x07);
        kprint(curr->name, 0x0F);
        kprint("\n", 0x07);
        curr = curr->next;
    }
}

int ramdisk_delete_file(char* name) {
    ram_file_t* curr = ram_files_head;
    ram_file_t* prev = NULL;

    while (curr) {
        if (strcmp(curr->name, name) == 0) {
            if (prev == NULL) { // Deleting the head
                ram_files_head = curr->next;
            } else {
                prev->next = curr->next;
            }
            // Free the allocated memory
            kfree(curr->data);
            kfree(curr);
            return 1; // Success
        }
        prev = curr;
        curr = curr->next;
    }
    return 0; // Not found
}

