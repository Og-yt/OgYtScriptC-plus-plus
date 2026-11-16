.text
.align 2
.globl LocalServerConnect
.def LocalServerConnect; .scl 2; .type 32; .endef
.seh_proc LocalServerConnect
LocalServerConnect:
    sub sp, sp, #432
    .seh_stackalloc 432
    str x30, [sp, #424]
    .seh_save_reg x30, 424
    .seh_endprologue

    // Initialize Winsock 2.2. WSADATA occupies 408 bytes.
    mov w0, #0x0202
    add x1, sp, #8
    bl WSAStartup
    cbz w0, .Lstartup_ok
    bl WSASetLastError
    mov x0, #-1
    b .Lconnect_done

.Lstartup_ok:
    mov w0, #2                  // AF_INET
    mov w1, #1                  // SOCK_STREAM
    mov w2, wzr                 // IPPROTO_IP
    bl socket
    cmn x0, #1                  // INVALID_SOCKET
    b.ne .Lsocket_created
    bl WSAGetLastError
    str w0, [sp]
    bl WSACleanup
    ldr w0, [sp]
    bl WSASetLastError
    mov x0, #-1
    b .Lconnect_done

.Lsocket_created:
    str x0, [sp]
    adrp x1, .Lloopback_addr
    add x1, x1, :lo12:.Lloopback_addr
    mov w2, #16                 // sizeof(sockaddr_in)
    bl connect
    cbz w0, .Lconnect_ok

    bl WSAGetLastError
    str w0, [sp, #8]
    ldr x0, [sp]
    bl closesocket
    bl WSACleanup
    ldr w0, [sp, #8]
    bl WSASetLastError
    mov x0, #-1
    b .Lconnect_done

.Lconnect_ok:
    ldr x0, [sp]

.Lconnect_done:
    .seh_startepilogue
    ldr x30, [sp, #424]
    .seh_save_reg x30, 424
    add sp, sp, #432
    .seh_stackalloc 432
    .seh_endepilogue
    ret
.seh_endproc

.align 2
.globl LocalServerDisconnect
.def LocalServerDisconnect; .scl 2; .type 32; .endef
.seh_proc LocalServerDisconnect
LocalServerDisconnect:
    sub sp, sp, #32
    .seh_stackalloc 32
    str x30, [sp, #24]
    .seh_save_reg x30, 24
    .seh_endprologue

    cmn x0, #1                  // Reject INVALID_SOCKET without changing refcount.
    b.ne .Ldisconnect_socket
    mov w0, #10038              // WSAENOTSOCK
    bl WSASetLastError
    mov x0, #-1
    b .Ldisconnect_done

.Ldisconnect_socket:
    bl closesocket
    cbz w0, .Lcleanup_winsock
    bl WSAGetLastError
    str w0, [sp]
    bl WSACleanup
    ldr w0, [sp]
    bl WSASetLastError
    mov x0, #-1
    b .Ldisconnect_done

.Lcleanup_winsock:
    bl WSACleanup
    cbz w0, .Ldisconnect_ok
    bl WSAGetLastError
    bl WSASetLastError
    mov x0, #-1
    b .Ldisconnect_done

.Ldisconnect_ok:
    mov x0, #0

.Ldisconnect_done:
    .seh_startepilogue
    ldr x30, [sp, #24]
    .seh_save_reg x30, 24
    add sp, sp, #32
    .seh_stackalloc 32
    .seh_endepilogue
    ret
.seh_endproc

.section .rdata,"dr"
.align 2
.Lloopback_addr:
    .byte 2, 0                    // sin_family = AF_INET
    .byte 0x1f, 0x90              // sin_port = 8080
    .byte 127, 0, 0, 1            // sin_addr = 127.0.0.1
    .zero 8
