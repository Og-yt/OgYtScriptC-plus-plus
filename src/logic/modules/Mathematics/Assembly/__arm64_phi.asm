.text
.p2align 2
.global __arm64_phi
.def __arm64_phi; .scl 2; .type 32; .endef

__arm64_phi:
    // Register allocation
    // w0 = n
    // w1 = result
    // w2 = p
    // w3 = quotient
    // w4 = remainder

    // if (n <= 0) return 0;
    cmp w0, #0
    b.le .Lphi_error

    // result = n
    mov w1, w0

    // p = 2
    mov w2, #2

.L_LOOP_I:
    // for (; p <= n / p; p++)
    sdiv w3, w0, w2     // w3 = n / p
    cmp w2, w3          // Compare p and (n / p)
    b.gt .Lend_I        // if (p > n / p) break;

    // if (n % p == 0)
    msub w4, w3, w2, w0 // w4 = n - (w3 * p)
    cbnz w4, .Lend_if   // Skip if n % p != 0

.Lwhile:
    // while (n % p == 0)
    sdiv w3, w0, w2     // w3 = n / p
    msub w4, w3, w2, w0 // w4 = n % p
    cbnz w4, .Lend_while

    // n /= p
    mov w0, w3          // n = n / p

    b .Lwhile

.Lend_while:
    // result -= result / p
    sdiv w3, w1, w2     // w3 = result / p
    sub w1, w1, w3      // result -= w3

.Lend_if:
    // p++
    add w2, w2, #1      // p = p + 1

    b .L_LOOP_I

.Lend_I:
    // if (n > 1)
    cmp w0, #1
    b.le .Lphi_return   // Skip if n <= 1

    // result -= result / n
    sdiv w3, w1, w0     // w3 = result / n
    sub w1, w1, w3      // result -= w3

.Lphi_return:
    // Set return value
    mov w0, w1

    ret

.Lphi_error:
    // return 0;
    mov w0, #0
    ret