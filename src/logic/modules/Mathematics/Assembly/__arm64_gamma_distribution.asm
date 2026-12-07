.text
.p2align 2
.global __arm64_gamma_distribution
.def __arm64_gamma_distribution; .scl 2; .type 32; .endef

__arm64_gamma_distribution:
    // d0 = x
    // d1 = alpha
    // d2 = beta

    fcmp d0, #0.0
    b.le .L_return

    fcmp d1, #0.0
    b.le .L_return

    fcmp d2, #0.0
    b.le .L_return

    // Preserve registers
    stp x29, x30, [sp, #-48]!
    mov x29, sp
    stp d8, d9, [sp, #16]
    stp d10, d11, [sp, #32]

    // Preserve arguments
    fmov d8, d0             // x
    fmov d9, d1             // alpha
    fmov d10, d2            // beta

    // alpha * std::log(beta)
    fmov d0, d10
    bl log
    fmul d11, d9, d0

    // - std::lgamma(alpha)
    fmov d0, d9
    bl lgamma
    fsub d11, d11, d0

    // std::log(x)
    fmov d0, d8
    bl log

    // (alpha - 1.0) * std::log(x)
    fmov d1, #1.0
    fsub d1, d9, d1
    fmul d0, d0, d1

    // Add to logPDF
    fadd d11, d11, d0

    // beta * x
    fmul d0, d10, d8

    // logPDF -= beta * x
    fsub d0, d11, d0

    // return exp(logPDF)
    bl exp
    fmov d0, d0

    // Restore registers
    ldp d10, d11, [sp, #32]
    ldp d8, d9, [sp, #16]
    ldp x29, x30, [sp], #48

    ret

.L_return:
    fmov d0, xzr 
    ret