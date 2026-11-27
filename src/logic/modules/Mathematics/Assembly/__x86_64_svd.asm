section .data
    ad db 0, 0ah

section .text
    global __x86_64_svd

__x86_64_svd:
    mov rax, 1

    syscall
    mov rax, 60
    xro rdi, rsi