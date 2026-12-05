.text
.p2align 2
.global __arm64_quartic_equation
.def __arm64_quartic_equation; .scl 2; .type 32; .endef

__arm64_quartic_equation:
    // d0 = a
    // d1 = b
    // d2 = c 
    // d3 = d
    // d4 = e
    // x0 = roots

    // Allocate stack memory
    stp x29, x30, [sp, #-96]!
    mov x29, sp

    // Preserve registers
    stp x19, x20, [sp, #16]
    stp d8, d9, [sp, #32]
    stp d10, d11, [sp, #48]
    stp d12, d13, [sp, #64]
    stp d14, d15, [sp, #80]

    mov x19, x0

    // Validata leading coefficient
    fabs d5, d0
    adrp x9, .LC_EPS
    ldr d6, [x9, :lo12:.LC_EPS]

    fcmp d5, d6
    b.lt .L_QUARTIC_ERROR

    cbz x19, .L_QUARTIC_ERROR

    // Normalize coefficients
    fdiv d1, d1, d0 // b1
    fdiv d2, d1, d0 // c1
    fdiv d3, d3, d0 // d1
    fdiv d4, d4, d0 // e1

    // shift = b1 / 4.0
    fmov d5, #4.0
    fdiv d8, d1, d5 

    // b1_2 = b1 * b1
    fmul d6, d1, d1

    // p = c1 - (3.0 / 8.0) * b1_2
    fmov d5, #0.375
    fmul d5, d5, d6
    fsub d9, d2, d5

    // q = d1 - 0.5 * b1 * c1 + 0.125 * b1^3
    fmul d5, d1, d2
    fmov d7, #0.5
    fmul d5, d5, d7
    fsub d10, d3, d5

    fmul d5, d6, d1
    fmov d7, #0.125
    fmul d5, d5, d7
    fadd d10, d10, d5

    // r = e1 - 0.25 * b1 * b1
    fmul d5, d1, d3
    fmov d7, #0.25
    fmul d5, d5, d7
    fsub d11, d4, d5

    // r += (1.0 / 16.0) * b1^2 * c1
    fmul d5, d6, d2
    adrp x9, .LC_1_16
    ldr d7, [x9, :lo12:.LC_1_16]
    fmul d5, d5, d7
    fadd d11, d11, d5

    // r -= (3.0 / 256.0) * b1^4
    fmul d5, d6, d6
    adrp x9, .LC_3_256
    ldr d7, [x9, :lo12:.LC_3_256]
    fmul d5, d5, d7
    fsub d11, d11, d5

    // Special case:
    // y^4 + p * y^2 + r = 0
    fcmp d10, #0.0
    b.eq .L_BIQUARTIC

    // Resolvent cubic:
    // z^3 + 2 * p * z^2 + (p^2 - 4 * r) * z - q^2 = 0
    // c2 = 2 * p
    fadd d0, d9, d9

    // c1 = p * p - 4 * r
    fmul d1, d9, d9
    fmov d5, #4.0
    fmul d5, d11, d5
    fsub d1, d1, d5

    // c0 = -q * q
    fmul d2, d10, d10
    fneg d2, d2

    // Solve  resolvent cubic
    bl .L_SOLVE_REAL_CUBIC

    // z
    fmov d12, d0

    // z must be positive when q != 0
    fcmp d12, #0.0
    b.le .L_QUARTIC_NUMERIC_ERROR

    // alpha = sqrt(z)
    fsqrt d13, d12

    // beta = (p + z - q / alpha) / 2
    fdiv d15, d10, d13
    fadd d14, d9, d12
    fsub d14, d14, d15

    fmov d5, #0.5
    fmul d14, d14, d5

    // Solve:
    // y^2 + alpha * y + beta = 0
    fmov d0, d13
    fmov d1, d14
    fmov d2, d8
    mov x0, x19

    bl .L_SOLVE_QUADRATIC

    // gamma = (p + z + q / alpha) / 2
    fadd d14, d9, d12
    fadd d14, d14, d15

    fmov d5, #0.5
    fmul d14, d14, d5

    // Solve:
    // y^2 - alpha * y + gamma = 0
    fneg d0, d13
    fmov d1, d14
    fmov d2, d8
    add x0, x19, #32

    bl .L_SOLVE_QUADRATIC

    b .L_QUARTIC_SUCCESS

// Biquadratc equation
// y^4 + p * y^2 + r = 0

.L_BIQUARTIC:
    // disc = p * p - 4 * r
    fmul d0, d9, d9
    fmov d1, #4.0
    fmul d1, d11, d1
    fsub d0, d0, d1

    fcmp d0, #0.0
    b.lt .L_BIQUARTIC_COMPLEX

    // t1 = (-p + sqrt(disc)) / 2
    // t2 = (-p - sqrt(disc)) / 2
    fsqrt d1, d0
    fneg d2, d9

    fadd d12, d2, d1
    fsub d13, d2, d1

    fmov d3, #0.5
    fmul d12, d12, d3
    fmul d13, d13, d3

    // Solve y^2 - t1 = 0
    fmov d0, xzr
    fneg d1, d12
    fmov d2, d8
    mov x0, x19 

    bl .L_SOLVE_QUADRATIC

    // Solve y^2 - t2 = 0
    fmov d0, xzr
    fneg d1, d13
    fmov d2, d8
    add x0, x19, #32

    bl .L_SOLVE_QUADRATIC

    b .L_QUARTIC_SUCCESS

.L_BIQUARTIC_COMPLEX:
    // t = u +/- v * i
    // u = -p / 2
    // v = sqrt(-disc) / 2
    fneg d0, d0
    fsqrt d0, d0

    fmov d1, #0.5
    fmul d1, d0, d1 // v
    
    fmov d2, #0.5
    fneg d0, d9
    fmul d0, d0, d2 // u

    // magnitude = sqrt(u * u + v * v)
    fmul d2, d0, d0
    fmul d3, d1, d1
    fadd d2, d2, d3
    fsqrt d2, d2

    // real = sqrt((magnitude + u) / 2)
    fadd d3, d2 ,d0
    fmov d4, #0.5
    fmul d3, d3, d4
    fsqrt d3, d3

    // imag = sqrt((magnitude - u) / 2)
    fsub d4, d2, d0
    fmov d5, #0.5
    fmul d4, d4, d5
    fsqrt d4, d4

    // Apply shift
    fsub d5, d3, d8
    fneg d6, d3
    fsub d6, d6, d8
    fneg d7, d4

    // roots[0]
    stp d5, d4, [x19, #0]

    // roots[1]
    stp d6, d7, [x19, #16]

    // roots[2]
    stp d5, d7, [x19, #32]

    // roots[3]
    stp d6, d4, [x19, #48]

    b .L_QUARTIC_SUCCESS

// Return status
.L_QUARTIC_SUCCESS:
    mov w0, #0
    b .L_QUARTIC_RETURN

.L_QUARTIC_ERROR:
    mov w0, #-1
    b .L_QUARTIC_RETURN

.L_QUARTIC_NUMERIC_ERROR:
    mov w0, #-2

.L_QUARTIC_RETURN:
    // Restore registers
    ldp d14, d15, [sp, #80]
    ldp d12, d13, [sp, #64]
    ldp d10, d11, [sp, #48]
    ldp d8,   d9,   [sp, #32]
    ldp x19, x20, [sp, #16]

    ldp x29, x30, [sp], #96
    ret

// Solve quardratic equation
// y^2 + A * y + B = 0
//
// d0 = A
// d1 = B
// d2 = shift
// x0 = output pointer

.p2align 2

.L_SOLVE_QUADRATIC:
    // disc = A * A - 4 * B
    fmul d3, d0, d0
    fmov d4, #4.0
    fmul d4, d1, d4
    fsub d3, d3, d4

    // base = -A / 2 - shift
    fneg d4, d0
    fmov d5, #0.5
    fmul d4, d4, d5
    fsub d4, d4, d2

    fcmp d3, #0.0
    b.lt .L_QUADRATIC_COMPLEX

    // Real roots
    fsqrt d3, d3
    fmul d3, d3, d5

    fadd d6, d4, d3
    fsub d7, d4, d3

    // imag = 0.0
    fmov d5, xzr

    stp d6, d5, [x0, #0]
    stp d7, d5, [x0, #16]

    ret

.L_QUADRATIC_COMPLEX:
    // imag = sqrt(-disc) / 2
    fneg d3, d3
    fsqrt d3, d3 
    fmul d3, d3, d5

    fneg d6, d3

    // Complex conjugate roots
    stp d4, d3, [x0, #0]
    stp d4, d6, [x0, #16]

    ret

// Solve one real cubic root
// x^3 + c2 * x^2 + c1 * x + c0 = 0
//
// d0 = c2
// d1 = c1
// d2 = c0
// Return : d0

.p2align 2

.L_SOLVE_REAL_CUBIC:
    stp x29, x30, [sp, #-64]!
    mov x29, sp

    stp d8, d9, [sp, #16]
    stp d10, d11, [sp, #32]
    stp d12, d13, [sp, #48]

    // c2_3 = c2 / 3
    fmov d3, #3.0
    fdiv d8, d0, d3

    // p = c1 - c2 * c2_3
    fmul d4, d0, d8
    fsub d9, d1, d4

    // q =  * c2_3^3 - c2_3 * c1 + c0
    fmul d4, d8, d8
    fmul d4, d4, d8
    fadd d4, d4, d4

    fmul d5, d8, d1
    fsub d4, d4, d5
    fadd d10, d4, d2

    // disc = q * q / 4 + p * p * p / 27
    fmul d4, d10, d10
    fmov d5, #0.25
    fmul d4, d4, d5

    fmul d5, d9, d9
    fmul d5, d5, d9 

    fmov d6, #27.0
    fdiv d5, d5, d6
    fadd d11, d4, d5

    fcmp d11, #0.0
    b.lt .L_CUBIC_THREE_REAL
    b.eq .L_CUBIC_REPEATED

    // One real root
    fsqrt d12, d11

    // -q / 2
    fneg d13, d10
    fmov d3, #0.5
    fmul d13, d13, d3

    // u = cbrt(-q / 2 + sqrt(disc))
    fadd d0, d13, d12
    bl cbrt
    fmov d9, d0

    // v = cbrt(-q / 2 - sqrt(disc))
    fsub d0, d13, d12
    bl cbrt

    // result = u + v - c2_3
    fadd d0, d0, d9 
    fsub d0, d0, d8

    b .L_CUBIC_RETURN

.L_CUBIC_REPEATED:
    // u = cbrt(-q / 2)
    fneg d0, d10
    fmov d1, #0.5
    fmul d0, d0, d1

    bl cbrt

    // Select the largest real root:
    // max(2 * u, -u)
    fadd d1, d0, d0
    fneg d2, d0
    fmax d0, d1, d2

    fsub d0, d0, d8
    b .L_CUBIC_RETURN

.L_CUBIC_THREE_REAL:
    // r = sqrt(-p^3 / 27)
    fmul d0, d9, d9
    fmul d0, d0, d9 
    fneg d0, d0

    fmov d1, #27.0
    fdiv d0, d0, d1
    fsqrt d12, d0

    // cos_theta = (-q / 2) / r
    fneg d0, d10
    fmov d1, #0.5
    fmul d0, d0, d1
    fdiv d0, d0, d12 

    // Clamp to [-1.0, 1.0]
    fmov d1, #1.0
    fmin d0, d0, d1

    fmov d1, #-1.0
    fmax d0, d0, d1

    // theta = acos(cos_theta)
    bl acos

    // cos(theta / 3)
    fmov d1, #3.0
    fdiv d0, d0, d1

    bl cos
    fmov d13, d0

    // cbrt(r)
    fmov d0, d12
    bl cbrt

    // u0 = 2 * cbrt(r) * cos(theta / 3)
    fadd d0, d0, d0
    fmul d0, d0, d13

    // Largest real root
    fsub d0, d0, d8

.L_CUBIC_RETURN:
    ldp d12, d13, [sp, #48]
    ldp d10, d11, [sp, #32]
    ldp d8, d9, [sp, #16]

    ldp x29, x30, [sp], #64
    ret

// Constants
.section .rdata, "dr"
.p2align 3

.LC_EPS:
    .double 1.0e-12

.LC_1_16:
    .double 0.0625

.LC_3_256:
    .double 0.01171875