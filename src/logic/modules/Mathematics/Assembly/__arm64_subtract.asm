.text
.global __arm64_subtract

__arm64_subtract:
    // Scan a, b
    scvtf d0, x0 // a -> d0
    scvtf d1, x1 // b -> d1

    // a - b
    fsub d2, d0, d1 // d0 - d1

    ret