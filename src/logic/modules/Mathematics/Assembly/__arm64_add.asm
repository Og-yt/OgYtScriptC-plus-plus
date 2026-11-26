.text
.global __arm64_add

__arm64_add:
    // Scan a, b
    scvtf d0, x0 // a -> d0
    scvtf d1, x1 // b -> d1

    // add,  a + b
    fadd d2, d0, d1 // d0 + d1

    ret