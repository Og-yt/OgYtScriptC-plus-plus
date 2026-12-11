.text
.p2align 2
.global __arm64_simpsons_method
.def __arm64_simpsons_method; .scl 2; .type 32; .endef

__arm64_simpsons_method:
    cmp w2, #0
    b.le .L_invalid

    tbnz w2, #0, .L_invalid

    // double h = (b_val - a_val) / sub_val
    scvtf d0, w0 
    scvtf d1, w1
    scvtf d2, w2

    fsub d3, d1, d0
    fdiv d3, d3, d2

    // Initialize variables
    fmov d4, xzr
    mov x3, #0
    sxtw x4, w2

    fmov d16, #2.0
    fmov d17, #3.0
    fmov d18, #4.0

.L_LOOP_I:
    cmp x3, x4
    b.gt .L_END_LOOP_I

    // double x = a_val + i * h
    scvtf d5, x3
    fmul d5, d5, d3
    fadd d5, d5, d0

    // double fx = x * x
    fmul d6, d5, d5

    cbz x3, .L_add
    cmp x3, x4
    b.eq .L_add

    tbnz x3, #0, .L_odd

    fmul d6, d6, d16
    b .L_add

.L_odd:
    fmul d6, d6, d18

.L_add:
    fadd d4, d4, d6

    add x3, x3, #1
    b .L_LOOP_I

.L_END_LOOP_I:
    fdiv d3, d3, d17
    fmul d0, d3, d4

    ret

.L_invalid:
    fmov d0, xzr
    ret