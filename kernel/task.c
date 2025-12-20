// kernel/task.c
#include "task.h"
#include "kheap.h"
#include "utils.h"

static task_t* volatile current_task = NULL;
static task_t* volatile ready_queue = NULL;

void init_multitasking() {
    current_task = (task_t*)kmalloc(sizeof(task_t));
    current_task->pid = 1;
    current_task->state = TASK_RUNNING;
    current_task->next = current_task; // Points to itself initially
    ready_queue = current_task;
}

void create_task(void (*entry_point)()) {
    task_t* new_task = (task_t*)kmalloc(sizeof(task_t));
    new_task->pid = 2; // In a real OS, you'd increment a global counter
    
    uint32_t* stack = (uint32_t*)kmalloc(4096); 
    uint32_t* esp = stack + 1024; 

    *(--esp) = (uint32_t)entry_point;
    *(--esp) = 0; // ebp
    *(--esp) = 0; // edi
    *(--esp) = 0; // esi
    *(--esp) = 0; // edx
    *(--esp) = 0; // ecx
    *(--esp) = 0; // ebx
    *(--esp) = 0; // eax

    new_task->regs.esp = (uint32_t)esp;
    new_task->state = TASK_READY;

    // --- CRITICAL FIX: Circular Insertion ---
    // Insert the new task between current_task and whatever current_task was pointing to.
    // This ensures: Main -> NewTask -> (Old Next Task) -> Main
    new_task->next = current_task->next;
    current_task->next = new_task;
}

extern void switch_to_task(uint32_t* old_esp, uint32_t new_esp);

void yield() {
    task_t* last = current_task;
    current_task = current_task->next;
    
    // Perform the actual switch
    switch_to_task(&(last->regs.esp), current_task->regs.esp);
}

void timer_callback() {
    static int ticks = 0;
    ticks++;

    // Every 50 ticks (roughly 500ms by default), switch tasks
    if (ticks % 50 == 0) {
        // We don't use yield() directly because yield() is designed 
        // for manual calls. We'll call switch_to_task directly here.
        
        task_t* last = current_task;
        current_task = current_task->next;

        // If there's only one task, don't bother switching
        if (last == current_task) return;

        switch_to_task(&(last->regs.esp), current_task->regs.esp);
    }
}