.text
.globl asm_print_execute
asm_print_execute:
    stp x29, x30, [sp, #-16]!
    mov x29, sp
    mov x16, x2
    mov x2, x3
    blr x16
    ldp x29, x30, [sp], #16
    ret
