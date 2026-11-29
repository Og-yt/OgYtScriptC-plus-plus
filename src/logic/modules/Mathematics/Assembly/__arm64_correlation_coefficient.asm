.text
.p2align 2
.global __arm64_correlation_coefficient
.def __arm64_correlation_coefficient; .scl 2; .type 32; .endef

__arm64_correlation_coefficient:
    // x0 = arrX, x1 = arrY, w2 = coreSize
    cmp w2, #1
    b.le .Lsize_empty

    // Initialize variables
    mov w3, #0
    fmov d1, xzr
    fmov d2, xzr

.L_LOOP_I:
    cmp w3, w2
    b.ge .L_END_LOOP_I

    // Load array elements
    ldr w4, [x0, w3, sxtw #2]
    ldr w5, [x1, w3, sxtw #2]

    // Convert int to double
    scvtf d3, w4
    scvtf d4, w5

    // Calculate sums
    fadd d1, d1, d3
    fadd d2, d2, d4

    add w3, w3, #1
    b .L_LOOP_I

.L_END_LOOP_I:
.L_MEAN:
    scvtf d5, w2

    // Calculate means
    fdiv d1, d1, d5
    fdiv d2, d2, d5

    // Initialize accumulators
    fmov d0, xzr
    fmov d6, xzr
    fmov d7, xzr

    mov w3, #0

.L_SECOND_LOOP_I:
    cmp w3, w2
    b.ge .L_SECOND_LOOP_I_END

    // Load array elements
    ldr w4, [x0, w3, sxtw #2]
    ldr w5, [x1, w3, sxtw #2]

    scvtf d3, w4
    scvtf d4, w5

    // Calculate deviations
    fsub d3, d3, d1
    fsub d4, d4, d2

    // Accumulate products and squared deviations
    fmadd d0, d3, d4, d0
    fmadd d6, d3, d3, d6
    fmadd d7, d4, d4, d7

    add w3, w3, #1
    b .L_SECOND_LOOP_I

.L_SECOND_LOOP_I_END:
.L_variable_empty:
    fcmp d6, #0.0
    b.eq .Lsize_empty

    fcmp d7, #0.0
    b.eq .Lsize_empty

.L_last:
    fmul d6, d6, d7
    fsqrt d6, d6
    fdiv d0, d0, d6
    ret

.Lsize_empty:
    fmov d0, xzr
    ret