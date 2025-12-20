#include "vfs.h"
#include <stddef.h> // for NULL

vfs_node_t* fs_root = NULL; // The root of the filesystem

uint32_t read_fs(vfs_node_t* node, uint32_t offset, uint32_t size, uint8_t* buffer) {
    // If the node has a read function (is a file), call it
    if (node->read != NULL)
        return node->read(node, offset, size, buffer);
    else
        return 0;
}

uint32_t write_fs(vfs_node_t* node, uint32_t offset, uint32_t size, uint8_t* buffer) {
    // If the node has a write function (is a file), call it
    if (node->flags == FS_FILE && node->write != NULL)
        return node->write(node, offset, size, buffer);
    else
        return 0;
}

vfs_node_t* finddir_fs(vfs_node_t* node, char* name) {
    // If the node has a finddir function (is a directory), call it
    if (node->flags == FS_DIRECTORY && node->finddir != NULL)
        return node->finddir(node, name);
    else
        return NULL;
}