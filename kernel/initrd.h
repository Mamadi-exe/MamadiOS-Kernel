#ifndef INITRD_H
#define INITRD_H

#include "vfs.h"
#include <stdint.h>


// Initialize the fake disk
vfs_node_t* init_initrd();

void create_file(char* name, char* contents);
int ramdisk_delete_file(char* name);
void ramdisk_list_files();
struct ram_file* find_ram_file(char* name);
uint32_t initrd_write(vfs_node_t* node, uint32_t offset, uint32_t size, uint8_t* buffer);

#endif