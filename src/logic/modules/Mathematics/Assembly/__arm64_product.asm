.text
.global __arm64_product

__arm64_product:
    // Scan a, b
    scvtf d0, x0
    scvtf d1, x1

    // a * b
    fmul d2, d0, d1 // d0 * d1