.text
.global __arm64_quotient

__arm64_quotient:
    // Scan a, b
    scvtf d0, x0
    scvtf d1, x1

    // a / b
    fdiv d2, d0, d1 // d0 / d1