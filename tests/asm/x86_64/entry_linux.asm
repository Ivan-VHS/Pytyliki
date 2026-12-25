; Freestanding Linux ELF smoke entry: no CRT startup and no libc.
bits 64
extern asm_add_checked
global _start

section .text
_start:
    xor ebp, ebp
    sub rsp, 16
    mov rdi, 40
    mov rsi, 2
    lea rdx, [rsp]
    call asm_add_checked
    test eax, eax
    jnz .failure
    cmp qword [rsp], 42
    jne .failure
    mov eax, 60
    xor edi, edi
    syscall

.failure:
    mov eax, 60
    mov edi, 1
    syscall

section .note.GNU-stack noalloc noexec nowrite progbits
