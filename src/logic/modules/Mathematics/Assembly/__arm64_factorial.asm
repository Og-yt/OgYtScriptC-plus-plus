.text
.p2align 2
.global __arm64_factorial
.def __arm64_factorial; .scl 2; .type 32; .endef

__arm64_factorial:
    // Validate input (0 <= n <= 20)
    cmp w0, #0
    b.lt .Lerror
    /*
    if (n <= 0)
    {
        return -1;
    }
    */

    cmp w0, #20
    b.gt .Lerror
    /*
    if (n >= 20)
    {
        return -1;
    }
    */

    // Initialize result
    mov x1, #1 // int fact = 1;

.L_LOOP_I:
    cmp w0, #1
    b.le .Lend

    // result *= n
    mul x1, x1, x0

    // n--
    sub w0, w0, #1 // <--- ???

    b .L_LOOP_I

.Lend:
    mov x0, x1

    ret // printf("%d", n); <--- ???

// return -1; 
.Lerror:
    mov x0, #-1

    ret