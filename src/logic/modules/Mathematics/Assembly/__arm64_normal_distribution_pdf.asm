.text
.p2align 2
.global __arm64_normal_distribution_pdf
.def __arm64_normal_distribution_pdf; .scl 2; .type 32; .endef

__arm64_normal_distribution_pdf:
    // d0 = x
    // d1 = mean
    // d2 = stdDev

    fcmp d2, #0.0
    b.le .L_return

    // Preserve registers
    stp x29, x30, [sp, #-32]!
    mov x29, sp
    str d8, [sp, #16]

    // exponent = -0.5 * pow((x - mean) / stdDev, 2)
    fsub d0, d0, d1
    fdiv d0, d0, d2
    fmul d0, d0, d0
    fmov d4, #-0.5
    fmul d0, d0, d4

    // Load PI
    adrp x9, .L_normal_pi
    ldr d3, [x9, :lo12:.L_normal_pi]

    // denominator = stdDev * sqrt(2.0 * pi)
    fmov d4, #2.0
    fmul d3, d3, d4
    fsqrt d3, d3
    fmul d8, d2, d3

    // exp(exponent)
    bl exp

    // return exp(exponent) / denominator
    fdiv d0, d0, d8

    // Restore registers
    ldr d8, [sp, #16]
    ldp x29, x30, [sp], #32
    ret

.L_return:
    fmov d0, xzr
    ret

.section .rdata,"dr"
.p2align 3

.L_normal_pi:
    .double 3.14159265358979323846