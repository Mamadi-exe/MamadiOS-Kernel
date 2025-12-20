// kernel/utils.h
#ifndef UTILS_H
#define UTILS_H

#include <stdint.h>
#include <stddef.h> // for size_t

// --- String and Memory Functions ---
void* memcpy(void* dest, const void* src, size_t count);
void* memset(void* dest, int val, size_t count);
int strcmp(const char* s1, const char* s2);

int strlen(const char* str);
char* strcpy(char* dest, const char* src);
int strncmp(const char* s1, const char* s2, uint32_t n);

// --- Printing Functions ---
void kprint_dec(uint32_t n);

void int_to_ascii(int n, char str[]);
void reverse(char s[]);

#endif