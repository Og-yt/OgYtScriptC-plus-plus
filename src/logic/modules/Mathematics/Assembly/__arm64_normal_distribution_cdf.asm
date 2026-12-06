.text
.p2align 2
.global __arm64_normal_distribution_cdf
.def __arm64_normal_distribution_cdf; .scl 2; .type 32; .endef

__arm64_normal_distribution_cdf:
    // d0 = x
    // d1 = mean
    // d2 = stdDev
    fcmp d2, #0.0
    b.le .Lreturn

    // Preserve registers
    stp x29, x30, [sp, #-16]!
    mov x29, sp

    // valueForERF = (x - mean) / (stdDev * sqrt(2))
    fsub d0, d0, d1
    fmov d1, #2.0
    fsqrt d1, d1
    fmul d2, d2, d1
    fdiv d0, d0, d2

    // erf(valueForERF)
    bl erf

    // return 0.5 * (1.0 + erf(valueForERF))
    fmov d1, #1.0
    fadd d0, d0, d1

    fmov d1, #0.5
    fmul d0, d0, d1

    // Restore registers
    ldp x29, x30, [sp], #16
    ret

.Lreturn:
    fmov d0, xzr
    ret