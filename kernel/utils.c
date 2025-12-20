// kernel/utils.c
#include "utils.h"
#include "kernel.h" // For kprint

// Implementation of memcpy
void* memcpy(void* dest, const void* src, size_t count) {
    const char* sp = (const char*)src;
    char* dp = (char*)dest;
    
    for (size_t i = 0; i < count; i++) {
        dp[i] = sp[i];
    }
    return dest;
}

// Implementation of kprint_dec (copied from the earlier step)
void kprint_dec(uint32_t n) {
    if (n == 0) {
        kprint("0", 0x0F);
        return;
    }
    
    char buffer[12]; 
    int i = 10;
    buffer[11] = '\0';
    
    uint32_t temp_n = n;
    
    while (temp_n != 0) {
        buffer[i] = (temp_n % 10) + '0';
        temp_n /= 10;
        i--;
    }
    kprint(&buffer[i + 1], 0x0F);
}

void* memset(void* dest, int val, size_t count) {
    char* dp = (char*)dest;
    for (size_t i = 0; i < count; i++) {
        dp[i] = (char)val;
    }
    return dest;
}

int strcmp(const char* s1, const char* s2) {
    while (*s1 && (*s1 == *s2)) {
        s1++;
        s2++;
    }
    return *(const unsigned char*)s1 - *(const unsigned char*)s2;
}

int strlen(const char* str) {
    int len = 0;
    while (str[len]) len++;
    return len;
}

char* strcpy(char* dest, const char* src) {
    char* ptr = dest;
    while (*src) {
        *dest++ = *src++;
    }
    *dest = '\0';
    return ptr;
}

int strncmp(const char* s1, const char* s2, uint32_t n) {
    while (n > 0 && *s1 && (*s1 == *s2)) {
        s1++;
        s2++;
        n--;
    }
    if (n == 0) return 0;
    return *(unsigned char*)s1 - *(unsigned char*)s2;
}