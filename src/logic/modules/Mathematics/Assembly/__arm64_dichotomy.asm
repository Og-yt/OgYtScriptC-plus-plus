.text
.p2align 2
.global __arm64_dichotomy
.def __arm64_dichotomy; .scl 2; .type 32; .endef

__arm64_dichotomy:
    // x0 = function pointer
    // d0 = a (left endpoint)
    // d1 = b (right endpoint)
    // d2 = tolerance

    // Prologue
    stp x29, x30, [sp, #-128]!
    mov x29, sp

    stp x19, x20, [sp, #16]
    stp x21, x22, [sp, #32]
    stp d8, d9, [sp, #48]
    stp d10, d11, [sp, #64]
    stp d12, d13, [sp, #80]
    stp d14, d15, [sp, #96]

    // Save function pointer and parameters
    mov x19, x0           // function pointer
    fmov d8, d0           // a
    fmov d9, d1           // b
    fmov d10, d2          // tolerance
    
    // Initialize iteration counter and result flag
    mov w20, #0           // iteration count
    mov w21, #0           // success flag (0 = failed, 1 = converged)

    // Calculate f(a) and f(b)
    fmov d0, d8
    blr x19
    fmov d11, d0          // fa = f(a)

    fmov d0, d9
    blr x19
    fmov d12, d0          // fb = f(b)

    // Check if fa * fb >= 0 (signs must be opposite)
    fmul d13, d11, d12
    fcmp d13, #0.0
    b.ge .L_DICHOTOMY_FAILED

.L_DICHOTOMY_LOOP:
    cmp w20, #100
    b.ge .L_DICHOTOMY_END

    // c = a + (b - a) / 2.0
    fsub d13, d9, d8      // d13 = b - a
    fmov d0, #2.0
    fdiv d13, d13, d0     // d13 = (b - a) / 2.0
    fadd d14, d8, d13     // c = a + (b - a) / 2.0

    // Calculate f(c)
    fmov d0, d14
    blr x19
    fmov d15, d0          // fc = f(c)

    // Check convergence: |f(c)| < tolerance
    fabs d0, d15
    fcmp d0, d10
    b.mi .L_DICHOTOMY_CONVERGED

    // Check convergence: (b - a) / 2.0 < tolerance
    fabs d0, d13
    fcmp d0, d10
    b.mi .L_DICHOTOMY_CONVERGED

    // Update interval based on signs
    // if (fa * fc) < 0: b = c, fb = fc
    // else: a = c, fa = fc
    fmul d0, d11, d15
    fcmp d0, #0.0
    b.ge .L_DICHOTOMY_RIGHT_HALF

    // Left half: b = c, fb = fc
    fmov d9, d14
    fmov d12, d15
    b .L_DICHOTOMY_NEXT_ITER

.L_DICHOTOMY_RIGHT_HALF:
    // Right half: a = c, fa = fc
    fmov d8, d14
    fmov d11, d15

.L_DICHOTOMY_NEXT_ITER:
    add w20, w20, #1
    b .L_DICHOTOMY_LOOP

.L_DICHOTOMY_CONVERGED:
    mov w21, #1
    fmov d8, d14          // Store result in d8

.L_DICHOTOMY_END:
    // Prepare return values
    // x0 (d0) = root
    // x1 = iterations (w1)
    // x2 = converged flag (w2)
    
    fmov d0, d8           // root

    mov w1, w20           // iterations
    mov w2, w21           // converged flag

    // Epilogue
    ldp d14, d15, [sp, #96]
    ldp d12, d13, [sp, #80]
    ldp d10, d11, [sp, #64]
    ldp d8, d9, [sp, #48]
    ldp x21, x22, [sp, #32]
    ldp x19, x20, [sp, #16]

    ldp x29, x30, [sp], #128
    ret

.L_DICHOTOMY_FAILED:
    mov w21, #0           // Not converged
    b .L_DICHOTOMY_END
