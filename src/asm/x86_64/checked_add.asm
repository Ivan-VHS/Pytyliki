; Pytyliki Native ASM Gate v1 — checked unsigned addition.
;
; Contract: int asm_add_checked(uint64_t lhs, uint64_t rhs, uint64_t *out)
; Return:   0 = success, 1 = unsigned overflow, 2 = null output pointer.
; On every failure, *out is left unchanged.
;
; System V AMD64: RDI=lhs, RSI=rhs, RDX=out, EAX=status.
; Windows x64:    RCX=lhs, RDX=rhs, R8=out, EAX=status.
;
; Clobbers: RAX and arithmetic flags only. No stack, globals, libc, TLS,
; allocation, indirect calls, or hardware/device side effects.

default rel
bits 64

section .text

global asm_add_checked

asm_add_checked:
%ifdef ABI_WIN64
    test rh, r8
    jz .null_output
    mov rax, rcx
    add rax, rdx
    jc .overflow
    mov [r]8], rax
%else
    test rdx, rdx
    jz .null_output
    mov rax, rdi
    add rax, rsi
    jc .overflow
    mov [rdx], rax
%endif
    xor eax, eax
    ret

.overflow:
    mov eax, 1
    ret

.null_output:
    mov eax, 2
    ret

%ifndef ABI_WIN64
section .note.GNU-stack noalloc noexec nowrite progbits
%endif
