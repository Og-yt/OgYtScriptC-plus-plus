.text
.global __double_integral_int_ex1

__double_integral_int_ex1:
    scvtf d0, w0 // f ->    d0
    scvtf d1, w1 // Xmin -> d1
    scvtf d2, w2 // Xmax -> d2
    scvtf d3, w3 // Ymin -> d3
    scvtf d4, w4 // Ymax -> d4

    // Initialize constants.
    mov w5, #100 // w5 = 100 ->            w5
    scvtf d16, w5  // d16 = w5, d16 = 100 -> d16
    fmov d17, #0.5 // d17 = 0.5 ->           d17

    // dx = (Xmax - Xmin) / 100.0
    fsub d5, d2, d1  // d2 - d1, Xmax - Xmin ->      d5
    fdiv d5, d5, d16 // (Xmax - Xmin) / d16 (100) -> d5

    // dy = (Ymax - Ymin) / 100.0
    fsub d6, d4, d3  // d4 - d3, Ymax - Ymin ->      d6
    fdiv d6, d6, d16 // (Ymax - Ymin) / d16 (100) -> d6

    // result = 0.0
    fmov d7, xzr // result = 0.0 -> d7

    // Initialize the outer loop counter.
    mov w6, #0 // i = 0

.Louter_loop:
    // Check i < 100
    cmp w6, #100
    b.ge .Lreturn

    // x = Xmin + (i + 0.5) * dx
    scvtf d18, w6      // i counter. ->                                     d18
    fadd d18, d18, d17 // i + 0.5, d18 + d17 ->                             d18
    fmul d18, d18, d5  // (i + 0.5) * ((Xmin - Xmax) / d16 (100)) ->        d18
    fadd d18, d18, d1  // (i + 0.5) * ((Xmin - Xmax) / d16 (100)) + Xmin -> d18

    // Initialize the inner loop counter.
    mov w7, #0 // j = 0

.Linner_loop:
    // Check j < 100
    cmp w7, #100
    b.ge .Louter_next

    // y = Ymin + (j + 0.5) * dy
    scvtf d19, w7      // j counter. ->                                     d19
    fadd d19, d19, d17 // j + 0.5, d19 + d17 ->                             d19
    fmul d19, d19, d6  // (j + 0.5) * ((Ymax - Ymin) / 100) ->        d19
    fadd d19, d19, d3  // (j + 0.5) * ((Ymax - Ymin) / 100) + Ymin -> d19

    // f * x * f * y * dx * dy
    fmul d20, d0, d18  // f * ((i + 0.5) * ((Xmin - Xmax) / d16 (100)) + Xmin), d0 * d18 ->                                                                    d20
    fmul d20, d20, d0  // (f * ((i + 0.5) * ((Xmin - Xmax) / d16 (100)) + Xmin)) * f, d20 * d0 ->                                                              d20
    fmul d20, d20, d19 // ((f * ((i + 0.5) * ((Xmin - Xmax) / d16 (100)) + Xmin)) * f) * ((j + 0.5) * ((Ymin - Ymax) / d17 (100)) + Ymin) = <n1>, d20 * d19 -> d20
    fmul d20, d20, d5  // n1 * ((Xmin - Xmax) / 100) ->                                                                                                        d20
    fmul d20, d20, d6  // (n1 * ((Xmin - Xmax) / 100)) * ((Ymin - Ymax) / 100) ->                                                                              d20 = < n2 >

    // result += n2
    fadd d7, d7, d20

    // j++
    add w7, w7, #1 // j += 1, w7 += 1
    b .Linner_loop // <-- ???

.Louter_next:
    // i++
    add w6, w6, #1 // i += 1, w6 += 1
    b .Louter_loop

.Lreturn:
    // Convert double to signed integer.
    fcvtzs w0, d7

    ret