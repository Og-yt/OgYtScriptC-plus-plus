.text
.globl __r_svd_scalar

__r_svd_scalar:
    // d0..d5 = a..f
    scvtf   d0, x0 // a -> d0
    scvtf   d1, x1 // b -> d1
    scvtf   d2, x2 // c -> d2
    scvtf   d3, x3 // d -> d3
    scvtf   d4, x4 // e -> d4
    scvtf   d5, x5 // f -> d5

    // aa = a*a + b*b + c*c
    fmul    d6, d0, d0   // a * a, d0 * d0 ->                    d6
    fmul    d18, d1, d1  // b * b, d1 * d1 ->                    d18
    fadd    d6, d6, d18  // (a * a) + (b * b), d6 + d18 == n ->  d6
    fmul    d18, d2, d2  // c * c, d2 * d2 ->                    d18
    fadd    d6, d6, d18  // n + (c * c) ->                       d6
    // aa  -> d6

    // bb = d*d + e*e + f*f
    fmul    d7, d3, d3   // d * d, d3 * d3 ->                    d7
    fmul    d18, d4, d4  // e * e, d4 * d4 ->                    d18
    fadd    d7, d7, d18  // (d * d) + (e * e), d7 + d10 == m ->  d7
    fmul    d18, d5, d5  // f * f, d5 * d5 ->                    d18
    fadd    d7, d7, d18  // n + (f * f) ->                       d7
    // bb  ->  d7

    // ab = a*d + b*e + c*f
    fmul    d16, d0, d3    // a * b ->                   d16
    fmul    d18, d1, d4    // b * e ->                   d18
    fadd    d16, d16, d18  // (a * b) + (b * e) == o ->  d16
    fmul    d18, d2, d5    // c * f ->                   d18
    fadd    d16, d16, d18  // o + (c * f) ->             d16
    // ab  -> d16

    // discriminant = sqrt(max(0, trace^2 - 4*(aa*bb - ab^2)))
    fadd    d17, d6, d7    // aa + bb ->                             d17
    fmul    d19, d6, d7    // aa * bb ->                             d19
    fmul    d18, d16, d16  // ab * ab ->                             d18
    fsub    d19, d19, d18  // d19 - d18, ((aa * bb) - (ab * ab)) ->  d19
    fmov    d18, #4.0      // d18 = 4.0  <double> ->                 d18
    fmul    d19, d19, d18  // d19 * d18 -> ((aa * bb) * 4 ->         d19
    fmul    d18, d17, d17  // (aa + bb) ^ 2, d17 ^ 2 ->              d18
    fsub    d19, d18, d19  // ((aa + bb) ^ 2) - (aa * bb) ->         d19
    // discriminant  -> d19

    fcmp    d19, #0.0   // d19 = 0 <double> ->  d19

    b.vs    .Ldisc_zero // function < Ldisc_zero() > , var b.vs
    b.ge    .Ldisc_sqrt // function < Ldisc_sqrt() > , var b.ge

/* ---------- */
.Ldisc_zero:            // --- Ldisc_zero() function
    fmov    d19, #0.0   // d19 = 0.0 -> d19

/* ---------- */
.Ldisc_sqrt:            // --- Ldisc_sqrt() function
    fsqrt   d19, d19    // sqrt(d19)

    // result = sqrt(max(0, (trace + discriminant) / 2))
    fadd    d0, d17, d19  // (aa + bb) + sqrt(((aa + bb) ^ 2) - (aa * bb)) ->            d0
    fmov    d18, #0.5     // d18 = 0.5
    fmul    d0, d0, d18   // d0 * 0.5 , (aa + bb) + sqrt(((aa + bb) ^ 2) - (aa * bb)) -> d0
    fcmp    d0, #0.0      // d0 = 0

    b.vs    .Lresult_zero //
    /*
        if (d0 is NaN)
        {
            jump to clamp to 0.0
        }
    */

    b.ge    .Lresult_sqrt //
    /*
        if (d0 >= 0.0)
        {
            skip clamping and jump tp sqrt()
        }
    */

/* ---------- */
.Lresult_zero:
    fmov    d0, #0.0 // d0 = 0.0

/* ---------- */
.Lresult_sqrt:
    fsqrt   d0, d0 // √d0, sqrt(d0) -> d0
    ret

// fcmp --> https://support.arm.com/documentation/ddi0602/2024-09/SIMD-FP-Instructions/FCMP--Floating-point-quiet-compare--scalar--?lang=en
// fmov --> https://support.arm.com/documentation/ddi0602/2024-09/SIMD-FP-Instructions/FMOV--scalar--immediate---Floating-point-move-immediate--scalar--?lang=en