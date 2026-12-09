.text
.p2align 2
.global __arm64_newton_method
.def __arm64_newton_method; .scl 2; .type 32; .endef

__arm64_newton_method:
    // x0 = function pointer
    // d0 = initial value

    // Prologue
    stp x29, x30, [sp, #-96]!
    mov x29, sp

    stp x19, x20, [sp, #16]
    stp d8, d9, [sp, #32]
    stp d10, d11, [sp, #48]
    stp d12, d13, [sp, #64]
    str d14, [sp, #80]

    // Initialize variables
    mov x19, x0
    mov w20, #0
    fmov d8, d0

    // h = 1e-5
    adrp x9, .L_NEWTON
    ldr d10, [x9, :lo12:.L_NEWTON]

    // tolerance = 1e-7
    adrp x9, .L_NEWTON_TOLERANCE
    ldr d11, [x9, :lo12:.L_NEWTON_TOLERANCE]

.L_NEWTON_LOOP:
    cmp w20, #100
    b.ge .L_NEWTON_FAILED

    fmov d0, d8
    blr x19
    fmov d9, d0

    // fabs(y) < tolerance
    fabs d1, d9
    fcmp d1, d11
    b.mi .L_NEWTON_CONVERGED

    // f(x + h)
    fadd d0, d8, d10
    blr x19
    fmov d12, d0 

    // f(x - h)
    fsub d13, d12, d0

    // 2.0 * h
    fmul d1, d10, d10

    // derivative
    fdiv d13, d13, d1

    fcmp d13, #0.0
    b.eq .L_NEWTON_FAILED

    // next_x = x - y / derivative
    fdiv d1, d9, d13
    fsub d14, d8, d1

    // fabs(next_x - x)
    fsub d1, d14, d8
    fabs d1, d1

    // Update x and iterations
    fmov d8, d14
    add w20, w20, #1

    fcmp d1, d11
    b.mi .L_NEWTON_CONVERGED

    b .L_NEWTON_LOOP

.L_NEWTON_CONVERGED:
    mov w9, #1
    b .L_NEWTON_RETURN

.L_NEWTON_FAILED:
    mov w9, #0

.L_NEWTON_RETURN:
    fmov x0, d8

    mov w1, w20

    orr x1, x1, x9, lsl #32

    // Epilogue
    ldr d13, [sp, #80]
    ldp d12, d13, [sp, #64]
    ldp d10, d11, [sp, #48]
    ldp d8, d9, [sp, #32]
    ldp x19, x20, [sp, #16]

    ldp x29, x30, [sp], #96
    ret

.section .rdata, "dr"
.p2align 3

.L_NEWTON:
    .double 1e-5

.L_NEWTON_TOLERANCE:
    .double 1e-7
