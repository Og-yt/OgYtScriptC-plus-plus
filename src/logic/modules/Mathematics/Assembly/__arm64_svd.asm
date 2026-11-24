.text
.globl __r_svd_scalar

__r_svd_scalar:
    // d0..d5 = a..f
    scvtf   d0, x0 // a
    scvtf   d1, x1 // b
    scvtf   d2, x2 // c
    scvtf   d3, x3 // d
    scvtf   d4, x4 // e
    scvtf   d5, x5 // f

    // aa = a*a + b*b + c*c
    fmul    d6, d0, d0   // a * a, d0 * d0
    fmul    d18, d1, d1  // b * b, d1 * d1
    fadd    d6, d6, d18  // (a * a) + (b * b), d6 + d18 == n
    fmul    d18, d2, d2  // c * c, d2 * d2
    fadd    d6, d6, d18  // n + (c * c)

    // bb = d*d + e*e + f*f
    fmul    d7, d3, d3
    fmul    d18, d4, d4
    fadd    d7, d7, d18
    fmul    d18, d5, d5
    fadd    d7, d7, d18

    // ab = a*d + b*e + c*f
    fmul    d16, d0, d3
    fmul    d18, d1, d4
    fadd    d16, d16, d18
    fmul    d18, d2, d5
    fadd    d16, d16, d18

    // discriminant = sqrt(max(0, trace^2 - 4*(aa*bb - ab^2)))
    fadd    d17, d6, d7
    fmul    d19, d6, d7
    fmul    d18, d16, d16
    fsub    d19, d19, d18
    fmov    d18, #4.0
    fmul    d19, d19, d18
    fmul    d18, d17, d17
    fsub    d19, d18, d19

    fcmp    d19, #0.0
    b.vs    .Ldisc_zero
    b.ge    .Ldisc_sqrt
.Ldisc_zero:
    fmov    d19, #0.0
.Ldisc_sqrt:
    fsqrt   d19, d19

    // result = sqrt(max(0, (trace + discriminant) / 2))
    fadd    d0, d17, d19
    fmov    d18, #0.5
    fmul    d0, d0, d18
    fcmp    d0, #0.0
    b.vs    .Lresult_zero
    b.ge    .Lresult_sqrt
.Lresult_zero:
    fmov    d0, #0.0
.Lresult_sqrt:
    fsqrt   d0, d0
    ret
