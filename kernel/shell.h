// kernel/shell.h
#ifndef SHELL_H
#define SHELL_H

#include <stdint.h>
#include <stdbool.h>

#define MAX_COMMAND_LENGTH 256

// Shell state variables
extern char input_buffer[MAX_COMMAND_LENGTH];
extern int buffer_index;
extern volatile char* video_memory;

void start_shell();
void shell_process_command();
void shell_handle_input(char key);
bool strings_equal(const char* s1, const char* s2);

#endif