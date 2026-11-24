.text
.global __double_integral_int_fase

__double_integral_int_fase:
    scvtf d0, w0 // f    -> d0
    scvtf d1, w1 // Xmin -> d1
    scvtf d2, w2 // Xmax -> d2
    scvtf d3, w3 // Ymin -> d3
    scvtf d4, w4 // Ymax -> d4

    // f ^ 2
    fmul d0, d0, d0 // d0 ^2 -> d0

    // Xmax ^ 2 - Xmin ^ 2
    fmul d1, d1, d1 // Xmax ^ 2
    fmul d2, d2, d2 // Xmin ^ 2
    fmul d2, d2, d1 // (Xmax ^ 2) - (Xmin ^ 2) -> d2 < n1 >

    // Ymax ^ 2 - Ymin ^ 2
    fmul d3, d3, d3 // Ymax ^ 2
    fmul d4, d4, d4 // Ymin ^ 2
    fsub d4, d4, d3 // (Ymax ^ 2) - (Ymin ^ 2) -> d4 < n2 >

    // Compute the integral.
    fmul d0, d0, d2 // (f ^ 2) * n1 -> i1
    fmul d0, d0, d4 // (f ^ 2) * n2 -> i2

    fmov d5, #0.25  // d5 = 0.25
    fmul d0, d0, d5 // d0, d0 = 0.25 | i1, i2 = 0.25

    fcvtzs w0, d0

    ret