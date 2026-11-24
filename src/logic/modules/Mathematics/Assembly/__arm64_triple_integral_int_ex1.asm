.text
.global __triple_integral_int_ex1

__triple_integral_int_ex1:
    // Save callee-saved registers.
    stp x29, x30, [sp, #-112]!
    mov x29, sp

    stp x19, x20, [sp, #16]
    stp x21, x22, [sp, #32]
    
    stp d8, d9, [sp, #48]
    stp d10, d11, [sp, #64]
    stp d12, d13, [sp, #80]
    stp d14, d15, [sp, #96]

    // Preserve the function pointer
    mov x19, x0

    // Convert the lower bounds to double.
    scvtf d12, w1 // Xmin
    scvtf d13, w3 // Ymin
    scvtf d14, w5 // Zmin

    // Convert the upper bounds to double.
    scvtf d0, w2 // Xmax
    scvtf d1, w4 // Ymax
    scvtf d2, w6 // Zmax

    // Initialize contasts.
    mov w7, #100  // w7 = 100 ->             w7
    scvtf d16, w7   // d16 = w17, d16 = 100 -> d16
    scvtf d15, #0.5 // d15 = 0.5 ->            d15

    // dx = (Xmax - Xmin) / 100.0
    fsub d9, d0, d12 // Xmax - Xmin
    fdiv d9, d9, d16 // (Xmax - Xmin) / 100 -> d9

    // dy = (Ymax - Ymin) / 100.0
    fsub d10, d1, d13  // Ymax - Ymin
    fdiv d10, d10, d16 // (Ymax - Ymin) / 100 -> d10

    // dz = (Zmax - Zmin) / 100.0
    fsub d11, d2, d14  // Zmax - Zmin
    fdiv d11, d11, d16 // (Zmax - Zmin) / 100 -> d11

    // result = 0.0
    fmov d8, xzr

    // i = 0
    mov w20, #0 // w20 = 0

.Louter_loop:
    cmp w20, #100
    b.ge .Lreturn

    // j = 0
    mov w21, #0

.Lmiddle_loop:
    cmp w21, #100
    b.ge .Louter_next

    mov w22, #0

.Linner_loop:
    cmp w22, #100
    b.ge .Lmiddle_next

    // x = Xmin + (i + 0.5) * dx
    scvtf d0, w20    // 
    fadd d0, d0, d15 // i + 0.5 ->                  n1
    fmul d0, d0, d9  // n1 * (Xmax - Xmin) / 100 -> n2
    fadd d0, d0, d12 // n2 + Xmin

    // y = Ymin + (j + 0.5) * dy
    scvtf d1, w21    // 
    fadd d1, d1, d15 // j + 0.5 ->                  n3
    fmul d1, d1, d10 // n3 * (Ymax - Ymin) / 100 -> n4
    fadd d1, d1, d13 // n4 + Ymin

    // z = Zmin + (k + 0.5) * dz
    scvtf d2, w22    // 
    fadd d2, d2, d15 // k + 0.5 ->                  n5
    fmul d2, d2, d11 // n5 * (Zmax - Zmin) / 100 -> n6
    fadd d2, d2, d14 // n6 + Zmin

    // Call f(x, y, z)
    blr x19

    // f(x, y, z) * dx * dy * dz
    fmul d0, d0, d9  // 
    fmul d0, d0, d10 // 
    fmul d0, d0, d11 // 

    // result += d0
    fadd d8, d8, d0

    // k++
    add w22, w22, #1 // w22 += i
    b .Linner_loop

.Lmiddle_next:
    // j++
    add w21, w21, #1
    b .Lmiddle_loop

.Louter_next:
    // i++
    add w20, w20, #1
    b .Louter_loop

.Lreturn:
    // Convert the result to signed integer
    fcvtzs w0, d8

    // Restore callee-saved registers.
    ldp d14, d15, [sp, #96]
    ldp d12, d13, [sp, #80]
    ldp d10, d11, [sp, #64]
    ldp d8, d9, [sp, #48]

    ldp x21, x22, [sp, #32]
    ldp x19, x20, [sp, #16]

    ldp x29, x30, [sp], #112

    ret