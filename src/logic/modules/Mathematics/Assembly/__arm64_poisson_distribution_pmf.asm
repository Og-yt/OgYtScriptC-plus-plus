.text
.p2align 2
.global __arm64_poisson_distribution_pmf

__arm64_poisson_distribution_pmf:
    // w0 = lambda
    // w1 = k

    cmp w0, #0
    b.le .Lreturn

    cmp w1, #0
    b.lt .Lreturn

    // Preserve registers
    stp x29, x30, [sp, #-48]!
    mov x29, sp

    stp x19, x20, [sp, #16]
    str x21, [sp, #32]
    str d8, [sp, #40]

    // Preserve arguments
    mov w19, w0             // lambda
    mov w20, w1             // k

    // if (k == 0)
    cbz w20, .Lzero_k

    // double logFactorial = 0.0
    fmov d8, xzr

    // int i = 1
    mov x21, #1

.Lloop:
    // i <= k
    cmp x21, x20
    b.gt .Lend_loop

    // Convert i to double
    scvtf d0, x21

    // log(i)
    bl log

    // logFactorial += log(i)
    fadd d8, d8, d0

    // i++
    add x21, x21, #1
    b .Lloop

.Lend_loop:
    // log(lambda)
    scvtf d0, w19
    bl log

    // k * log(lambda)
    scvtf d1, w20
    fmul d0, d0, d1

    // k * log(lambda) - lambda
    scvtf d1, w19
    fsub d0, d0, d1

    // logProbability
    fsub d0, d0, d8

    // return exp(logProbability)
    bl exp
    b .Lrestore

.Lzero_k:
    // return exp(-lambda)
    scvtf d0, w19
    fneg d0, d0
    bl exp

.Lrestore:
    // Restore registers
    ldr d8, [sp, #40]
    ldr x21, [sp, #32]
    ldp x19, x20, [sp, #16]
    ldp x29, x30, [sp], #48
    ret

.Lreturn:
    fmov d0, xzr
    ret