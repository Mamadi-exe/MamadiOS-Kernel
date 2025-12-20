// kernel/task.h
#ifndef TASK_H
#define TASK_H

#include <stdint.h>

// This represents the state of the CPU registers when a task is suspended
typedef struct {
    uint32_t eax, ebx, ecx, edx, esi, edi, esp, ebp, eip, eflags;
} cpu_state_t;

typedef enum {
    TASK_RUNNING,
    TASK_READY,
    TASK_SLEEPING
} task_state_t;

typedef struct task {
    uint32_t pid;                // Process ID
    cpu_state_t regs;            // CPU registers state
    task_state_t state;          // Is it running or waiting?
    uint32_t* page_directory;    // Each task can have its own virtual memory!
    struct task* next;           // Linked list to the next task
} task_t;

void init_multitasking();
void create_task(void (*entry_point)());
void yield(); // Manually switch to the next task

#endif