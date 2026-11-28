.text
.p2align 2
.global __arm64_covariance
.def __arm64_covariance; .scl 2; .type 32; .endef

__arm64_covariance:
    // x0 = arrX
    // x1 = arrY
    // w2 = conSize
    cmp w0, #0
    b.le .Lsize_empty
    /*
    conSize <= 0 ? return 0 : "";
    */

    // Intialize variables
    mov w3, #0
    fmov d1, xzr
    fmov d2, xzr

.L_LOOP_I:
    cmp w3, w2
    b.ge .L_END_LOOP_I

    // Load array elements
    ldr w4, [x0, w3, sxtw #2]
    ldr w5, [x1, w3, sxtw #2]

    // Convert int to double
    scvtf d3, w4
    scvtf d4, w5

    // sumX += arrX[i]
    fadd d1, d1, d3

    // sumY += arrY[i]
    fadd d2, d2, d4

    // i++
    add w3, w3, #1
    b .L_LOOP_I

.L_END_LOOP_I:
.L_MEAN:
    // Convert conSize to double
    scvtf d5, w2

    // meanX = sumX / conSize
    fdiv d1, d1, d3

    // meanY = sumY / conSize
    fdiv d2, d2, d5

    // totalProductDiff = 0.0
    fmov d0, xzr

    // i = 0
    mov w3, #0

.L_LOOP_I_SECOND:
    cmp w3, w2
    b.ge .L_LOOP_I_SECOND_END

    // Load array elements
    ldr w4, [x0, w3, sxtw #2]
    ldr w5, [x0, w3, sxtw #2]

    // Convert int to double
    scvtf d3, w4
    scvtf d4, w5

    // arrX[i] - meanX
    fsub d3, d3, d1

    // arrY[i] - meanY
    fsub d4, d4, d2

    // Multiply the differences
    fmul d6, d3, d4

    // totalProductDiff += product
    fadd d0, d0, d6

    // i++
    add w3, w3, #1
    b .L_LOOP_I_SECOND

.L_LOOP_I_SECOND_END:
.L_return:
    // return totalProductDiff / conSize
    fdiv d0, d0, d5
    ret

.Lsize_empty:
    fmov d0, xzr
    ret