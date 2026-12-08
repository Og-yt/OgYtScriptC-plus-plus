.text
.p2align 2
.global __arm64_chi_squared_distribution
.def __arm64_chi_squared_distribution; .scl 2; .type 32; .endef

__arm64_chi_squared_distribution:
    // w0 = x
    // w1 = df

    cmp w1, #1
    b.lt .Lreturn_zero

    cmp w0, #0
    b.le .Lreturn_zero

    sub sp, sp, #48

    stp x29, x30, [sp, #0]
    stp d8, d9, [sp, #16]
    stp d10, d11, [sp, #32]

    mov x29, sp

    scvtf d8, w0
    scvtf d9, w1

    // k / 2.0
    fmov d0, #0.5
    fmul d9, d9, d0

    // Load ln(2)
    adrp x2, .L_ln2
    ldr d0, [x2, :lo12:.L_ln2]

    // (k / 2.0) * log(2.0)
    fmul d10, d9, d0

    // lgamma(k / 2.0)
    fmov d0, d9
    bl lgamma

    // logDenominator
    fadd d10, d10, d0

    // log(x)
    fmov d0, d8
    bl log

    // (k / 2.0) - 1.0
    fmov d1, #1.0
    fsub d11, d9, d1

    // ((k / 2.0) - 1.0) * log(x)
    fmul d11, d11, d0

    // x / 2.0
    fmov d1, #0.5
    fmul d1, d8, d1

    // logNumerator
    fsub d11, d11, d1

    // logPDF = logNumerator - logDenominator
    fsub d0, d11, d10

    // return exp(logPDF)
    bl exp

    ldp d10, d11, [sp, #32]
    ldp d8, d9, [sp, #16]
    ldp x29, x30, [sp, #0]

    add sp, sp, #48

    ret

.Lreturn_zero:
    fmov d0, xzr
    ret

.section .rdata, "dr"
.p2align 3

.L_ln2:
    .double 6931471805599453