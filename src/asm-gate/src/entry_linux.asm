default rel

global _start
extern ivhs_asm_add_nasm

section .text align=16
_start:
    endbr64
    xor ebp, ebp

    mov edi, 20
    mov esi, 22
    call ivhs_asm_add_nasm
    cmp eax, 42
    jne .failure

    xor edi, edi
    jmp .exit

.failure:
    mov edi, 1

.exit:
    mov eax, 60
    syscall

; Keep the entry object CET-compatible even when linked independently.
section .note.gnu.property note alloc noexec align=8
    dd 4
    dd 16
    dd 5
    db "GNU", 0
    dd 0xc0000002
    dd 4
    dd 3
    dd 0

section .note.GNU-stack noalloc noexec nowrite progbits
