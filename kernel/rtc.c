// kernel/rtc.c
#include "rtc.h"
#include "kernel.h"
#include "utils.h"  // For kprint_dec
#include <stdint.h>

// RTC I/O Ports
#define CMOS_ADDRESS 0x70
#define CMOS_DATA    0x71

// Helper function to read a byte from the RTC
uint8_t rtc_read(uint8_t reg) {
    outb(CMOS_ADDRESS, reg);
    return inb(CMOS_DATA);
}

// Function to convert BCD (Binary-Coded Decimal) format to standard binary
// The RTC often uses BCD (e.g., 59 is stored as 0x59, not 0x3B)
static uint8_t bcd_to_bin(uint8_t bcd) {
    return (bcd & 0x0F) + ((bcd / 16) * 10);
}

rtc_datetime_t rtc_read_datetime() {
    rtc_datetime_t dt;
    
    // Read the time and date registers
    dt.seconds = rtc_read(0x00);
    dt.minutes = rtc_read(0x02);
    dt.hours   = rtc_read(0x04);
    dt.day     = rtc_read(0x07);
    dt.month   = rtc_read(0x08);
    dt.year    = rtc_read(0x09);
    
    // Read Status Register B to determine format
    uint8_t reg_b = rtc_read(0x0B);
    
    // Check if the RTC uses BCD (most do)
    if (!(reg_b & 0x04)) {
        dt.seconds = bcd_to_bin(dt.seconds);
        dt.minutes = bcd_to_bin(dt.minutes);
        dt.hours   = bcd_to_bin(dt.hours);
        dt.day     = bcd_to_bin(dt.day);
        dt.month   = bcd_to_bin(dt.month);
        dt.year    = bcd_to_bin(dt.year);
    }
    
    // Calculate the full year (e.g., convert 24 to 2024)
    dt.year += 2000;
    
    return dt;
}

// Global helper from mem.c for printing numbers (we'll define it here for now)
// void kprint_dec(uint32_t n); // Declaration

void rtc_print_datetime() {
    rtc_datetime_t dt = rtc_read_datetime();
    
    kprint("\n--- Current System Time (RTC) ---\n", 0x0B);

    // Print MM/DD/YYYY
    kprint("Date: ", 0x07);
    
    kprint_dec(dt.month); kprint("/", 0x07);
    kprint_dec(dt.day); kprint("/", 0x07);
    kprint_dec(dt.year);
    
    kprint("\nTime: ", 0x07);
    
    // Print HH:MM:SS
    kprint_dec(dt.hours); kprint(":", 0x07);
    kprint_dec(dt.minutes); kprint(":", 0x07);
    kprint_dec(dt.seconds);
    kprint("\n", 0x07);
}