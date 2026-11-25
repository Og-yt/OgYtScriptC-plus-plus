.text
.p2align 2
.global __linear_equation
.def __linear_equation; .scl 2; .type 32; .endef

__linear_equation:
    // Convert arugments to double
    scvtf d0, w0 // a
    scvtf d1, w1 // b
    scvtf d2, w2 // c
    scvtf d3, w3 // d

    // a - c
    fsub d4, d0, d2

    // b - d
    fsub d5, d1, d3

    // Check if A - C == 0
    fcmp d4, #0.0
    b.eq .L_linear_nan

    // (b - d) / (a - c)
    fdiv d0, d5, d4
    
    ret

.L_linear_nan:
    // IEEE 754 Quiet NaN
    movz x8, #0x7FF8, lsl #48
    fmov d0, x8

    ret