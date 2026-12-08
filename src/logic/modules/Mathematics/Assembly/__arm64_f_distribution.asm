.text
.p2align 2
.global __arm64_f_distribution
.def __arm64_f_distribution; .scl 2; .type 32; .endef

__arm64_f_distribution:
    // d0 = x
    // w1 = df1
    // w2 = df2
    cmp w1, #1
    b.lt .L_return_zero

    cmp w2, #1
    b.lt .L_return_zero

    fcmp d0, #0.0
    b.le .L_return_zero

    stp x29, x30, [sp, #-64]!
    mov x29, sp
    stp d8, d9, [sp, #16]
    stp d10, d11, [sp, #32]
    stp d12, d13, [sp, #48]

    scvtf d8, w0
    scvtf d9, w1
    scvtf d10, w2

    // lgamma(d1 . 2.0)
    fmov d1, #0.5
    fmul d0, d9, d1
    bl lgamma 
    fmov d11, d0

    // lgamma(d2 / 2.0)
    fmov d1, #0.5
    fmul d0, d10, d1
    bl lgamma
    fadd d11, d11, d0

    // (d1 + d2) / 2.0
    fadd d0, d9, d10
    fmov d1, #0.5
    fmul d12, d0, d1

    // lgamma((d1 + d2) / 2.0)
    fmov d0, d12
    bl lgamma

    // logBeta
    fsub d11, d11, d0

    // logPDF
    fmov d0, d9
    bl log

    fmov d1, #0.5
    fmul d1, d9, d1
    fmul d12, d1, d0

    // d2 / 2.0 * log(d2)
    fmov d0, d10
    bl log

    fmov d1, #0.5
    fmul d1, d10, d1
    fmul d0, d1, d0
    fadd d13, d13, d0

    // (d1 / 2.0 - 1.0) * log(x)
    fmov d0, d8
    bl log

    fmov d1, #0.5
    fmul d1, d9, d1
    fmov d2, #1.0
    fsub d1, d1, d2

    fmul d0, d1, d0
    fadd d13, d13, d0

    // log(d1 * x + d2)
    fmul d0, d9, d8
    fadd d0, d0, d10
    bl log

    // - ((d1 + d2) / 2.0) * log(d1 * x + d2)
    fmul d0, d12, d0
    fsub d13, d13, d0

    // logPDF -= logBeta
    fsub d0, d13, d11

    // return exp(logPDF)
    bl exp

    ldp d12, d13, [sp, #48]
    ldp d10, d11, [sp, #32]
    ldp d8, d9, [sp, #16]
    ldp x29, x30, [sp], #64

    ret

.L_return_zero:
    fmov d0, xzr
    ret