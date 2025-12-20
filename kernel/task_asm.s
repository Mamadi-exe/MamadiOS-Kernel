; kernel/task_asm.s
bits 32

global switch_to_task

; void switch_to_task(uint32_t *old_esp, uint32_t new_esp);
switch_to_task:
    push ebp
    push edi
    push esi
    push edx
    push ecx
    push ebx
    push eax

    mov eax, [esp + 32] ; Location of old_esp
    mov [eax], esp      ; Save current ESP

    mov esp, [esp + 36] ; Load new_esp

    pop eax
    pop ebx
    pop ecx
    pop edx
    pop esi
    pop edi
    pop ebp
    ret


section .note.GNU-stack noalloc noexec nowrite progbits