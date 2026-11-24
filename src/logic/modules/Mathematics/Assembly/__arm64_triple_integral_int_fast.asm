.text
.global __triple_integral_int_fast

__triple_integral_int_fast:
    scvtf d0, w0 // f
    scvtf d1, w1 // Xmin
    scvtf d2, w2 // Xmax
    scvtf d3, w3 // Ymin
    scvtf d4, w4 // Ymax
    scvtf d5, d5 // Zmin
    scvtf d6, d6 // Zmax

    // f ^ 2
    fmul d0, d0, d0

    // Xmax ^ 2 - Xmin ^ 2
    fmul d1, d1, d1 // Xmax ^ 2
    fmul d2, d2, d2 // Xmin ^ 2
    fsub d2, d2, d1

    // Ymax ^ 2 - Ymin ^ 2
    fmul d3, d3, d3 // Ymax ^ 2
    fmul d4, d4, d4 // Ymin ^ 2
    fsub d4, d4, d3

    // Zmax ^ 2 - Zmin ^ 2
    fmul d5, d5, d5 // Zmax ^ 2
    fmul d6, d6, d6 // Zmin ^ 2
    fsub d6, d6, d5

    // Compute the integral.
    fmul d0, d0, d2
    fmul d0, d0, d4
    fmul d0, d0, d6

    fmov d7, #0.25
    fmul d0, d0, d7

    fcvtzs w0, d0

    ret