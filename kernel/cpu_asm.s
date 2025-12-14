; kernel/cpu_asm.s
bits 32

; void get_cpu_vendor_id(char* vendor_string);
; The argument (vendor_string pointer) is expected on the stack (at ESP+4)
global get_cpu_vendor_id

get_cpu_vendor_id:
    push ebp
    mov ebp, esp
    
    ; 1. Set EAX to 0 to get the Vendor ID
    mov eax, 0x0
    
    ; 2. Execute CPUID
    cpuid
    
    ; 3. The 12-byte vendor string is now in EBX, EDX, ECX
    ; EBX: 4 chars
    ; EDX: 4 chars
    ; ECX: 4 chars
    
    ; Get the pointer to the destination string from the stack
    mov edi, [ebp+8] ; Pointer to vendor_string (first argument)

    ; 4. Copy the results to the C buffer (EDI)
    ; Copy EBX (4 chars)
    mov [edi], ebx
    add edi, 4
    
    ; Copy EDX (4 chars)
    mov [edi], edx
    add edi, 4
    
    ; Copy ECX (4 chars)
    mov [edi], ecx
    
    ; 5. Null-terminate the string (13th byte)
    mov byte [edi+4], 0
    
    pop ebp
    ret