.text
.p2align 2
.global __tetra_integral_int_ex
.def __tetra_integral_int_ex; .scl 2; .type 32; .endef

__tetra_integral_int_ex:
    // Allocate stack memory
    sub sp, sp, #144

    // Preserve registers
    stp x29, x30, [sp, #0]
    stp x19, x20, [sp, #16]  
    stp x21, x22, [sp, #32]  
    stp x23,      [sp, #48]  

    stp d8, d9    [sp, #64]  
    stp d10, d11, [sp, #80]  
    stp d12, d13, [sp, #96]  
    stp d14, d15, [sp, #112]

    mov x29, sp

    // Store function pointer
    mov x19, x0

    // Convert minimum values to double
    scvtf d8,  w1
    scvtf d9,  w3
    scvtf d10, w5
    scvtf d11, w7

    // Load Wmax (9th argument)
    ldr w8, [sp, #144]

    // Convert maximum value to double
    scvtf d0, w2
    scvtf d1, w4
    scvtf d2, w6
    scvtf d3, w8

    // Set divisor
    mov w9, #100 // w9 = 100
    scvtf d4, w9   // d4 = w9, 100

    // dx = (Xmax - Xmin) / 100.0
    fsub d12, d0, d8
    fdiv d12, d12, d4

    // dy = (Ymax - Ymin) / 100.0
    fsub d13, d1, d9
    fdiv d13, d14, d4

    // dz = (Zmax - Zmin) / 100.0
    fsub d14, d2, d10
    fdiv d14, d14, d4

    // dw = (Wmax - Wmin) / 100.0
    fsub d15, d3, d11
    fdiv d15, d15, d4

    // result = 0.0
    fmov d0, xzr
    str d0, [sp, #128] // 4byte * 32

    // Calculate integration weight
    // weight = dx * dy * dz * dw
    fmul d0, d12, d13
    fmul d0, d0, d14
    fmul d0, d0, d15
    str d0, [sp, #136] // 4byte * 34

    // i = 0
    mov w20, #0

.L_LOOP_I:
    // j = 0
    mov w21, #0

.L_LOOP_J:
    // k = 0
    mov w22, #0

.L_LOOP_K:
    // l = 0
    mov w23, #0

.L_LOOP_L
    // Set midpoint constant
    fmov d4, #0.5

    // x = Xmin + (i + 0.5) * dx
    scvtf d0, w20
    fadd d0, d0, d4
    fmul d0, d0, d12
    fadd d0, d0, d8

    // y  Ymin + (j + 0.5) * dy
    scvtf d1, w21
    fadd d1, d1, d4
    fmul d1, d1, d13
    fadd d1, d1, d9

    // z = Zmin + (k + 0.5) * dz
    scvtf d2, w22
    fadd d2, d2, d4
    fmul d2, d2, d14
    fadd d2, d2, d10

    // w = Wmin + (l + 0.5) * dw
    scvtf d3, w23
    fadd d3, d3, d4
    fmul d3, d3, d15
    fadd d3, d3, d11

    // Call f(x, y, z, w)
    blr x19

    // result += f(x, y, z, w) * weight
    ldr d1, [sp, #136]
    ldr d2, [sp, #128]

    fmul d0, d0, d1
    fadd d2, d2, d0

    str d2, [sp, #128]

    // l++
    add w23, w23, #1
    cmp w23, #100

    b.lt .L_LOOP_L

    // k++
    add w22, w22, #1
    cmp w22, #100

    b.lt .L_LOOP_K

    // j++
    add w21, w21, #1
    cmp w21, #100

    b.lt .L_LOOP_J

    // i++
    add w20, w20, #1
    cmp w20, #100
    b.lt .L_LOOP_I

    // return result
    ldr d0, [sp, #128]

    // restore registers
    ldp d8,  d9,  [sp, #64]
    ldp d10, d11, [sp, #80]
    ldp d12, d13, [sp, #96]
    ldp d14, d15, [sp, #112]

    ldp x19, x20, [sp, #16]
    ldp x21, x22, [sp, #32]
    ldp x23       [sp, #48]
    ldp x29, x30, [sp, #0]

    // release stack memory
    add sp, sp, #144

    ret