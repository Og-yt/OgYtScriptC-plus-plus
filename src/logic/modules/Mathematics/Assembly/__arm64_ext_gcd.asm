.text
.p2align 2
.global __arm64_ext_gcd
.def __arm64_ext_gcd; .scl 2; .type 32; .endef

__arm64_ext_gcd:
    sxtw x0, w0
    sxtw x1, w1

    mov x4, #1
    mov x5, #0
    mov x6, #0
    mov x7, #1

.Lext_gcd_loop:
    cbz x1, .Lext_gcd_finish

    sdiv x8, x0, x1

    msub x9, x8, x1, x0
    mov x0, x1
    mov x1, x9

    msub x9, x8, x5, x4
    mov x4, x5
    mov x5, x9

    msub x9, x8, x7, x6
    mov x6, x7
    mov x7, x9

    b .Lext_gcd_loop

.Lext_gcd_finish:
    // Keep the GCD nonnegative and preserve Bezeout's identity
    cmp x0, #0
    b.ge .Lext_gcd_store

    neg x0, x0
    neg x4, x4
    neg x6, x6

.Lext_gcd_store:
    str x4, [x2]
    str x6, [x3]

    ret