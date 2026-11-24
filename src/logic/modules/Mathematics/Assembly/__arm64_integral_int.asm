.text
.global __integral_int

__integral_int:
    scvtf d0, x0 // min -> x0
    scvtf d1, x1 // max -> x1
    scvtf d2, x2 // dx ->  x2

    fsub d3, d2, d1 // x2 - x1, dx - max -> x3
    fmul d0, d0, d3 // x3 , (dx - max) * x0 -> x0

    ret // return x0 -> (dx - max) * x0