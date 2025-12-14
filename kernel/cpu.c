// kernel/cpu.c
#include "cpu.h"
#include "kernel.h" // For kprint

void cpu_print_info() {
    cpu_info_t info;
    
    // Call the assembly function to populate the vendor string
    get_cpu_vendor_id(info.vendor_string);

    kprint("\n--- CPU Information ---\n", 0x0B);
    kprint("Vendor ID: ", 0x07);
    kprint(info.vendor_string, 0x0E); // Print the vendor string
    kprint("\n", 0x07);
    
    kprint("Architecture: x86 (32-bit Protected Mode)\n", 0x07);
    kprint("Status: CPUID instruction supported.\n", 0x07);
}