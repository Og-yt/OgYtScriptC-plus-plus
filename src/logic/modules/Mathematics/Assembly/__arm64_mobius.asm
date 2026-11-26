.text
.p2align 2
.global __arm64_mobius
.def __arm64_mobius; .scl 2; .type 32; .endef

__arm64_mobius:
    // scvtf w0, d0

    // Validate input
    cmp w0, #0
    b.le .Lmobius_zero

    // count = 0
    mov w1, #0

    // i = 2
    mov w2, #2

.Lmobius_for:
    // i <= n / i
    sdiv w4, w0, w2
    cmp w2, w4
    b.gt .Lmobius_for_end

    // exp = 0
    mov w3, #0

.Lmobius_while:
    // quotient = n / i
    sdiv w4, w0, w2

    // remainder = n - quotient * i
    msub w5, w4, w2, w0

    // while (n % i == 0)
    cbnz w5, .Lmobius_while_end

    // n /= i
    mov w0, w4

    // exp++
    add w3, w3, #1

    // if (exp > 1)
    cmp w3, #1
    b.gt .Lmobius_zero

    b .Lmobius_while

.Lmobius_while_end:
    // if (exp == 1)
    cmp w3, #1
    b.ne .Lmobius_for_next

    // count++
    add w1, w1, #1

.Lmobius_for_next:
    // i++
    add w2, w2, #1

    b .Lmobius_for

.Lmobius_for_end:
    // if (n > 1)
    cmp w0, #1
    b.le .Lmobius_result

    // count++
    add w1, w1, #1

.Lmobius_result:
    // count % 2
    and w4, w1, #1

    // return 1 if count is even
    cbz w4, .Lmobius_positive

    // retunr -1
    mov w0, #-1
    ret

.Lmobius_positive:
    mov w0, #1
    ret

.Lmobius_zero:
    mov w0, #0
    ret