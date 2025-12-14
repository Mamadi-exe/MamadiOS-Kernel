// kernel/cpu.h
#ifndef CPU_H
#define CPU_H

#include <stdint.h>

// Structure to hold the vendor ID string
typedef struct {
    char vendor_string[13]; // 12 characters + null terminator
} cpu_info_t;

// Function defined in assembly to get CPU vendor string
extern void get_cpu_vendor_id(char* vendor_string);

// Function to print the CPU information
void cpu_print_info();

#endif