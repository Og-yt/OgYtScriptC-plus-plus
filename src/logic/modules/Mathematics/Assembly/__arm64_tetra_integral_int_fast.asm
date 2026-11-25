.text
.p2align 2
.global __tetra_integral_int_fast
.def __tetra_integral_int_fast; .scl 2; .type 32; .endef

__tetra_integral_int_fast:
    // Allocate stack memory
    sub sp, sp, #128

    // Preserve registers
    stp x29, x30, [sp, #0]
    stp x19, x20, [sp, #16]
    stp x21, x22, [sp, #32]

    stp d8,  d9,  [sp, #48]
    stp d10, d11, [sp, #64]
    stp d12, d13, [sp, #80]
    stp d14, d15, [sp, #96]

    mov x29, sp
    
    // Store function pointer
    mov x19, x0

    // Convert minimum values
    scvtf d8,  w1 // Xmin
    scvtf d9,  w3 // Ymin
    scvtf d10, w5 // Zmin
    scvtf d11, w7 // Wmin

    // Load ninth argument
    ldr w8, [sp, #128]

    // Convert maximum values
    scvtf d0, w2 // Xmax
    scvtf d1, w4 // Ymax
    scvtf d2, w6 // Zmax
    scvtf d3, w8 // Wmax

    // Set divitor
    mov w21, #100
    scvtf d4, w21

    // Calulate intervals
    fsub d12, d0, d8  // Xmax - Xmin
    fdiv d12, d12, d4 // (Xmax - Xmin) / 100 -> n1

    fsub d13, d1, d9  // Ymax - Ymin
    fdiv d13, d13, d4 // (Ymax - Ymin) / 100 -> n2

    fsub d14, d2, d10 // Zmax - Zmin
    fdiv d14, d14, d4 // (Zmax - Zmin) / 100 -> n3

    fsub d15, d3, d11 // Wmax - Wmin
    fdiv d15, d15, d4 // (Wmax - Wmin) / 100 -> n4

    // Calculate integration weight
    fmul d0, d12, d13 // n1 * n2
    fmul d0, d0, d14  // (n1 * n2) * n3
    fmul d0, d0, d15  // ((n1 * n2) * n3) * n4

    str d0, [sp, #112]

    // result = 0.0
    str xzr, [sp, #120]

    // n = 0
    mov w0, #0

    // limit = 10000000
    movz w22, #0xE100
    movk w22, #0x05F5, lsl #16

.Lintegral:
    // k = n % 100
    udiv w8, w20, w21      // 
    msub w12, w8, w21, w20 // 

    // k = (n / 10) % 100
    udiv w9, w8, w21      // 
    msub w11, w9, w21, w9 // 

    // j = (n / 10000) % 100
    udiv w10, w9, w21     // 
    msub w0, w10, w21, w9 // 

    // i = n / 1000000
    // i is stored in w10

    // midpoint constant
    fmov d4, #0.5 // d4 = 0.5

    // Calculate X
    ucvtf d0, w10         // 
    fadd d0, d0, d4       // 
    fmadd d0, d0, d12, d8 // 

    // Calculate Y
    ucvtf d1, w9          // 
    fadd d1, d1, d4       // 
    fmadd d1, d1, d13, d9 // 

    // Calculate Z
    ucvtf d2, w11
    fadd d2, d2, d4
    fmadd d2, d2, d14, d10

    // Calculate W
    ucvtf d3, w12
    fadd d3, d3, d4
    fmadd d3, d3, d15, d11

    // Call f(x, y, z, w)
    blr x19

    // result += f(x, y, z, w) * weight
    ldr d1, [sp, #112]
    ldr d2, [sp, #120]

    fmadd d2, d0, d1, d2

    str d2, [sp, #120]

    // n++
    add w20, w20, #1

    // Continue integration
    cmp w20, w22
    b.lo .Lintegral

    // return result
    ldr d0, [sp, #120]

    // restore registers
    ldp d8,  d9,  [sp, #48]
    ldp d10, d11, [sp, #64]
    ldp d12, d13, [sp, #80]
    ldp d14, d15, [sp, #96]

    ldp x19, x20, [sp, #16]
    ldp x21, x22, [sp, #32]
    ldp x29, x30, [sp, #0]

    // release stack memory
    add sp, sp, #128

    ret