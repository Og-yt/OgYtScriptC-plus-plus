.text
.p2align 2
.global __arm64_gamma
.def __arm64_gamma; .scl 2; .type 32; .endef

__arm64_gamma:
    // validate input: z >= 0.5
    fmov d1, #0.5      // d1 = 0.5
    fcmp d0, d1        // d0 = z; if (z >= 0.5)
    b.lt .Lgamma_error // 

    // Allocate stack memory
    stp x29, x30, [sp, #-48]!
    mov x29, sp

    // Preserve registers
    stp d8,  d9,  [sp, #16]
    stp d10, d11, [sp, #32]

    // z -= 1.0
    fmov d1, #1.0
    fsub d8, d0, d1

    // Load coefficient address
    adrp x1, .Lgamma_coeff
    add x1, x1, :lo12:.Lgamma_coeff

    // sum = coefficient[0]
    ldr d9, [x1] // d9 = [0]

    // i = 1
    mov w2, #1

.Lgamma_for:
    cmp w2, #9
    b.ge .Lgamma_for_end

    // Convert i to double
    scvtf d1, w2

    // denominator = z + i
    fadd d2, d8, d1 // d2 = d8 + d1

    // load coefficient[i]
    ldr d4, [x1, x2, sxtx #3]

    // sum += coefficient[i] / (z + i)
    fdiv d3, d3, d2 // d2 / d3<- ???
    fadd d9, d9, d3 // d3 + d9<- ???

    // i++
    add w2, w2, #1
    b .Lgamma_for

.Lgamma_for_end:
    // t = z + 7.5
    fmov d1, #7.5
    fadd d10, d8, d1

    // exponent = z + 0.5
    fmov d1, #0.5
    fadd d11, d8, d1

    // calculate log(t)
    fmov d0, d10
    bl log

    // exponent * log(t) - t
    fmul d0, d0, d11
    fsub d0, d0, d10

    // exp(exponent * log(t) - t)
    bl exp

    // multiply by sum
    fmul d0, d0, d9

    // load sqrt(2 * pi)
    adrp x1, .Lgamma_sqrt_2pi
    add x1, x1, :lo12:.Lgamma_sqrt_2pi
    ldr d1, [x1]

    // final result
    fmul d0, d0, d1

    // restore registers
    ldp d10, d11, [sp, #32]
    ldp d8,  d9,  [sp, #16]
    ldp x29, x30, [sp], #48
    ret

.Lgamma_error:
    // return quiet NaN
    movz x0, #0x7FF8, lsl #48
    fmov d0, x0
    ret

.section .rdata, "dr"
.p2align 2

.Lgamma_coeff:
    .double 0.99999999999980993
    .double 676.5203681218851
    .double -1259.1392167224028
    .double 771.32342877765313
    .double -176.61502916214059
    .double 12.507343278686905
    .double -0.13857109526572012
    .double 9.9843695780195716e-6
    .double 1.5056327351493116e-7

.Lgamma_sqrt_2pi:
    .double 2.5066282746310005024