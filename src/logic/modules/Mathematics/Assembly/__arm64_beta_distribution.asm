.text
.p2align 2
.global __arm64_beta_distribution
.def __arm64_beta_distribution; .scl 2; .type 32; .endef

__arm64_beta_distribution:
    // d0 = x
    // d1 = alpha
    // d2 = beta

    fcmp d1, #0.0
    b.le .Lbeta_return_zero

    fcmp d2, #0.0
    b.le .Lbeta_return_zero

    fmov d3, #1.0
    fcmp d0, d3
    b.gt .Lbeta_return_zero

    fcmp d0, #0.0
    b.eq .Lbeta_x_zero

    fcmp d0, d3
    b.eq .Lbeta_x_one

    stp x29, x30, [sp, #-64]!
    mov x29, sp

    stp d8, d9, [sp, #16]
    stp d10, d11, [sp, #32]
    stp d12, d13, [sp, #48]

    fmov d8, d0  // x 
    fmov d9, d1  // alpha
    fmov d10, d2 // beta

    // lgamma(alpha)
    fmov d0, d9
    bl lgamma
    fmov d11, d0

    // lgamma(beta)
    fmov d0, d10
    bl lgamma
    fadd d11, d11, d0

    // lgamma(alpha + beta)
    fadd d0, d9, d10
    bl lgamma

    // logBeta
    fsub d11, d11, d0

    // log(x)
    fmov d0, d8
    bl log

    // (alpha - 1.0) * log(x)
    fmov d1, #1.0
    fsub d1, d9, d1
    fmul d12, d1, d0

    // log(1.0 - x)
    fmov d0, #1.0
    fsub d0, d0, d8
    fmul d13, d1, d0

    // logPDF
    fadd d0, d12, d13
    fsub d0, d0, d11

    // return exp(logPDF)
    bl exp

    ldp d12, d13, [sp, #48]
    ldp d10, d11, [sp, #32]
    ldp d8, d9, [sp, #16]
    ldp x29, x30, [sp], #64

    ret

.Lbeta_x_zero:
    fmov d3, #1.0
    fcmp d1, d3

    // alpha > 1.0
    b.gt .Lbeta_return_zero

    // alpha == 1.0
    b.eq .Lbeta_return_zero

    // alpha < 1.0
    b .Lbeta_return_infinity

.Lbeta_x_one:
    fmov d3, #1.0
    fcmp d2, d3

    // beta > 1.0
    b.gt .Lbeta_return_zero

    // beta == 1.0
    b.eq .Lbeta_return_alpha

    // beta < 1.0
    b .Lbeta_return_infinity

.Lbeta_return_alpha:
    fmov d0, d1
    ret

.Lbeta_return_beta:
    fmov d0, d2
    ret

.Lbeta_return_zero:
    fmov d0, xzr
    ret

.Lbeta_return_infinity:
    movz x9, #0x7FF0, lsl #48
    fmov d0, x9
    ret