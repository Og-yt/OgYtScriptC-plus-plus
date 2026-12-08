.text
.p2align 2
.global __arm64_t_distribution
.def __arm64_t_distribution; .scl 2; .type 32; .endef

__arm64_t_distribution:
    // w0 = t
    // w1 = df

    cmp w1, #1
    b.lt .Lt_return_zero

    stp x29, x30, [sp, #-64]!
    mov x29, sp
    stp d8, d9, [sp, #16]
    stp d10, d11, [sp, #32]
    stp d12, d13, [sp, #48]

    scvtf d8, w0 // static_cast<double>()
    scvtf d9, w1 // static_cast<double>()

    // (nu + 1.0) / 2.0
    fmov d0, #1.0
    fadd d0, d9, d0
    fmov d1, #0.5
    fmul d10, d0, d1

    // logNumeratorGamma
    fmov d0, d10
    bl lgamma
    fmov d11, d0

    // Load PI
    adrp x9, .Lt_pi
    ldr d0, [x9, :lo12:.Lt_pi]

    // log(nu * pi)
    fmul d0, d9, d0
    bl log

    // 0.5 * log(nu * pi)
    fmov d1, #0.5
    fmul d12, d0, d1

    // lgamma(nu / 2.0)
    fmov d1, #0.5
    fmul d0, d9, d1
    bl lgamma

    // logDenominatorConstant
    fadd d12, d12, d0

    // pow(t, 2) / nu
    fmul d0, d8, d8
    fdiv d0, d0, d9

    // 1.0 + pow(t, 2) / nu
    fmov d1, #1.0
    fadd d0, d0, d1

    // log(1.0 + pow(t, 2) / nu)
    bl log

    // logBaseTerm
    fmul d13, d10, d0
    fneg d13, d13

    // logPDF = logNumeratorGamma - logDenominatorConstant + logBaseTerm
    fsub d0, d11, d12
    fadd d0, d0, d13

    // return exp(logPDF)
    bl exp

    ldp d12, d13, [sp, #48]
    ldp d10, d11, [sp, #32]
    ldp d8,  d9,  [sp, #16]
    ldp x29, x30, [sp], #64

    ret

.Lt_return_zero:
    fmov d0, xzr
    ret

.section .rdata, "dr"
.p2align 3

.Lt_pi:
    .double 3.14159265358979323846