.text
.globl kernel_add
.type kernel_add,@function
kernel_add:
    endbr64
    leal (%rdi,%rsi), %eax
    ret
.size kernel_add, .-kernel_add

.section .note.GNU-stack,"",@progbits
