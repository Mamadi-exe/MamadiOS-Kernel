#ifndef VFS_H
#define VFS_H

#include <stdint.h>

#define FS_FILE        0x01
#define FS_DIRECTORY   0x02

struct vfs_node;

// Define function types for file operations
typedef uint32_t (*read_type_t)(struct vfs_node*, uint32_t, uint32_t, uint8_t*);
typedef struct vfs_node* (*finddir_type_t)(struct vfs_node*, char* name);
typedef uint32_t (*write_type_t)(struct vfs_node*, uint32_t, uint32_t, uint8_t*);

typedef struct vfs_node {
    char name[128];     // Filename
    uint32_t flags;     // FS_FILE or FS_DIRECTORY
    uint32_t length;    // File size in bytes
    
    // Drivers (like initrd) will fill these with their specific functions
    read_type_t read;
    finddir_type_t finddir;
    write_type_t write;
    
    
    struct vfs_node* ptr; // Used to point to file content or child nodes
} vfs_node_t;

extern vfs_node_t* fs_root; // Global pointer to "/"

// Standard API wrapper functions
uint32_t read_fs(vfs_node_t* node, uint32_t offset, uint32_t size, uint8_t* buffer);
vfs_node_t* finddir_fs(vfs_node_t* node, char* name);
uint32_t write_fs(vfs_node_t* node, uint32_t offset, uint32_t size, uint8_t* buffer);

#endif