.text
.globl _start
.type _start,@function
_start:
    endbr64
    movl $19, %edi
    movl $23, %esi
    call kernel_add
    cmpl $42, %eax
    jne .Lfailure
    xorl %edi, %edi
    jmp .Lexit
.Lfailure:
    movl $1, %edi
.Lexit:
    movl $60, %eax
    syscall
.size _start, .-_start

.section .note.GNU-stack,"",@progbits
