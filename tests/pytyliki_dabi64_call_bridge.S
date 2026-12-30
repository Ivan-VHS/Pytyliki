.text
.p2align 4
.globl pytyliki_test_call_add
.type pytyliki_test_call_add, @function
pytyliki_test_call_add:
    pushq %rbp
    movq %rsp, %rbp
    andq $-32, %rsp
    movq %rdi, %r10
    movq %rsi, %r11
    call pytyliki_duck_native_arithmetic_add
    movq %rbp, %rsp
    popq %rbp
    ret
.size pytyliki_test_call_add, .-pytyliki_test_call_add

.globl pytyliki_test_call_subtract
.type pytyliki_test_call_subtract, @function
pytyliki_test_call_subtract:
    pushq %rbp
    movq %rsp, %rbp
    andq $-32, %rsp
    movq %rdi, %r10
    movq %rsi, %r11
    call pytyliki_duck_native_arithmetic_subtract
    movq %rbp, %rsp
    popq %rbp
    ret
.size pytyliki_test_call_subtract, .-pytyliki_test_call_subtract

.globl pytyliki_test_call_multiply
.type pytyliki_test_call_multiply, @function
pytyliki_test_call_multiply:
    pushq %rbp
    movq %rsp, %rbp
    andq $-32, %rsp
    movq %rdi, %r10
    movq %rsi, %r11
    call pytyliki_duck_native_arithmetic_multiply
    movq %rbp, %rsp
    popq %rbp
    ret
.size pytyliki_test_call_multiply, .-pytyliki_test_call_multiply

.globl pytyliki_test_call_divide
.type pytyliki_test_call_divide, @function
pytyliki_test_call_divide:
    pushq %rbp
    movq %rsp, %rbp
    andq $-32, %rsp
    movq %rdi, %r10
    movq %rsi, %r11
    call pytyliki_duck_native_arithmetic_divide
    movq %rbp, %rsp
    popq %rbp
    ret
.size pytyliki_test_call_divide, .-pytyliki_test_call_divide

.globl pytyliki_test_call_add_then_subtract
.type pytyliki_test_call_add_then_subtract, @function
pytyliki_test_call_add_then_subtract:
    pushq %rbp
    movq %rsp, %rbp
    andq $-32, %rsp
    movq %rdi, %r10
    movq %rsi, %r11
    call pytyliki_duck_native_arithmetic_add_then_subtract
    movq %rbp, %rsp
    popq %rbp
    ret
.size pytyliki_test_call_add_then_subtract, .-pytyliki_test_call_add_then_subtract

.section .note.GNU-stack,"",@progbits
