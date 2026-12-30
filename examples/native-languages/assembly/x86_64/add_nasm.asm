default rel

section .text align=16
global ivhs_asm_add_nasm

ivhs_asm_add_nasm:
    endbr64
    lea rax, [rdi + rsi]
    ret

; NT_GNU_PROPERTY_TYPE_0: GNU_PROPERTY_X86_FEATURE_1_AND.
; Bit 0 enables IBT compatibility; bit 1 enables SHSTK compatibility.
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
