; boot.asm
bits 32
section .multiboot
    dd 0x1BADB002             ; Magic number for bootloader
    dd 0x0                    ; Flags
    dd - (0x1BADB002 + 0x0)   ; Checksum

section .text
global start
extern kernel_main            ; Defined in kernel.c

start:
    cli                       ; Block interrupts
    mov esp, stack_space      ; Set stack pointer
    
    ; ----------------------------------------------------
    ; !!! Pass Multiboot Arguments to kernel_main !!!
    ; ----------------------------------------------------
    mov ebx, 0x100000         ; Fake MBI pointer in EBX (Address)
    mov eax, 0x2BADB002       ; Multiboot Magic Number in EAX (Value)
    ; ----------------------------------------------------
    
    call kernel_main          ; Jump to C code: kernel_main(EAX, EBX)
    hlt                       ; Halt the CPU

section .bss
resb 8192                     ; 8KB for stack
stack_space:

section .text   

; --- KEYBOARD INTERRUPT HANDLER STUB ---
global keyboard_handler_asm
extern keyboard_handler_c

keyboard_handler_asm:
    ; Save all the registers before calling C code
    pusha
    
    ; Call the C-language handler
    call keyboard_handler_c
    
    ; Restore all the registers
    popa
    
    ; Return from interrupt (IRET)
    iret

global timer_handler_asm
extern timer_callback

timer_handler_asm:
    pusha            ; Save all registers (EAX, ECX, EDX, EBX, ESP, EBP, ESI, EDI)
    
    call timer_callback
    
    ; Send End-of-Interrupt (EOI) to the PIC
    mov al, 0x20
    out 0x20, al
    
    popa             ; Restore all registers
    iret             ; Return from interrupt