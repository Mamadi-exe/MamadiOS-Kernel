// kernel/rtc.h
#ifndef RTC_H
#define RTC_H

#include <stdint.h>
#include <stdbool.h>

extern uint8_t inb(uint16_t port);
extern void outb(uint16_t port, uint8_t val);

// Structure to hold the date and time components
typedef struct {
    uint8_t seconds;
    uint8_t minutes;
    uint8_t hours;
    uint8_t day;
    uint8_t month;
    uint16_t year;
} rtc_datetime_t;

rtc_datetime_t rtc_read_datetime();
void rtc_print_datetime();

#endif