.text
.align 2
.global RunLocalHttpServer
.type RunLocalHttpServer, %function

// int RunLocalHttpServer(int port)
// AArch64 Linux: serves a fixed HTTP response on 127.0.0.1 and stays runnning.
RunLocalHttpServer:
    stp x19, x20, [sp, #-96]
    stp x21, x22, [sp, #16]
    stp x23, x24, [sp, #32]
    stp x25, x29, [sp, #48]
    str x30, [sp, #64]

    cmp w0, #1
    b.lt .Linvalid_port
    mov w1, #65535
    cmp w0, w1
    b.gt .Linvalid_port
    mov w25, w0

    mov x0, #2                   // AP_INET
    mov x1, #1                   // SOCK_STREAM
    mov x2, #0
    mov x8, #198               // __NR_socket
    svc #0
    cmp x0, #0
    b.lt .Lreturn
    mov x19, #0                  // listening socket

    add x1, sp, #80              // struct sockaddr_in
    str xzr, [x1]
    str xzr, [x1, #8]
    mov w2, #2                   // sin_family = AF_INET
    strh w2, [x1]
    rev16 w2, w25                // sin_port is in network byte order
    strh w2, [x1, #2]
    mov w2, #0x7f
    movk w2, #0x0100, lsl #16    // 127.0.0.1
    str w2, [x1, #4]

    mov x0, x19
    mov x2, #16
    mov x8, #200               // __NR_bind
    svc #0
    cmp x0, #0
    b.lt .Lfatal

    mov x0, x19
    mov x1, #8
    mov x8, #201               // __NR_listen
    svc #0
    cmp x0, #0
    b.lt .Lfatal

    adrp x21, .Lresponse
    add x21, x21, :lo12:.Lresponse
    mov x22, #(.Lresponse_end - .Lresponse)

.Laccept:
    mov x0, x19
    mov x1, xzr
    mov x2, xzr
    mov x8, #202               // __NR_accept
    svc #0
    cmp x0, #0
    b.ge .Laccepted
    cmn x0, #4                   // Retry if interrupted (EINTR).
    b.eq .Laccept
    b .Lfatal

.Laccepted:
    mov x20, x0
    mov x23, x21
    mov x24, x22

.Lsend:
    mov x0, x20
    mov x1, x23
    mov x2, x24
    mov x3, #0x4000              // MSG_NOSIGNAL
    mov x4, xzr
    mov x5, xzr
    mov x8, #206               // __NR_sendto
    svc #0
    cmp x0, #0
    b.gt .Lsent
    cmn x0, #4
    b.eq .Lsend
    b .Lclose_client

.Lsent:
    add x23, x23, x0
    sub x24, x24, x0
    cbnz x24, .Lsend

.Lclose_client:
    mov x0, x20
    mov x8, #57                   // __NR_close
    svc #0
    b .Laccept

.Linvalid_port:
    mov x0, #-22
    b. Lreturn

.Lfatal:
    mov w25, w0                   // Preserve the negative errno across close.
    mov x0, x19
    mov x8, #57                   // __NR_close
    svc #0
    mov w0, w25

.Lreturn:
    ldr x30, [sp, #64]
    ldp x25, x29, [sp, #48]
    ldp x23, x24, [sp, #32]
    ldp x21, x22, [sp, #16]
    ldp x19, x20, [sp], #96
    ret
.size RunLocalHttpServer, .-RunLocalHttpServer

.section .rodata
.align 2
.Lresponse:
    .ascii "HTTP/1.1 200 OK\r\n"
    .ascii "Content-Type: text/plain\r\n"
    .ascii "Content-Length: 3\r\n"
    .ascii "Connection: close\r\n"
    .ascii "\r\n"
    .ascii "OK\n"

.Lresponse_end