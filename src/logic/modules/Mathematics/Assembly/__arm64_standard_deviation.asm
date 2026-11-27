.text
.p2align 2
.global __arm64_standard_deviation
.def __arm64_standard_deviation; .scl 2; .type 32; .endef

__arm64_standard_deviation:
    cmp w1, #0
    b.le .Lmedian_empty
    /*
    if (w1 <= 0)
    {
        return 0; <--- fmov d0, xzr
    }
    */

    // Insertion sort: start with arr[1].
    mov w2, #1 // i = 1

.Lmedian_sort:
    cmp w2, w1
    b.ge .Lmedian_select
    /*
    if (w2 >= w1)
    {
        .Lmedian_select block ---> |
    }
    */

.Lmedian_shift:
    cbz w4, .Lmedian_insert

    sub w5, w4, #1            // w5 = w4 - 1
    ldr w6, [x0, w5, sxtw #2] // w6 = x0[w5] -> #2 <-- ??? | --> n1

    cmp w6, w3
    b.le .Lmedian_insert
    /*
    if (w6 <= w3)
    {
        .Lmedian_insert block ---> |
    }
    */

    str w6, [x0, w4, sxtw #2]
    mov w4, w5 // --j
    b .Lmedian_shift

.Lmedian_insert:
    str w3, [x0, w4, sxtw #2] // arr[j] = key
    add w2, w2, #1            // w2 = w2 + 1, --> j++
    b .Lmedian_sort

.Lmedian_select:
    lsr w2, w1, #1               // w2 = w1 / 2 --> w1 <--- ???
    ldr w3, [x0, w2, sxtw #2]    // arr[mid] (w3[w2])

    scvtf d0, w3                 // (double)arr[mid] <--- what?

    tbnz w1, #0, .Lmedian_return // <-- tbnz <--- ???

    sub w2, w2, #1               // w2--, decrement
    ldr w3, [x0, w2, sxtw #2]    // arr[mid - 1] <--- ???

    scvtf d1, w3                 // (double)arr[mid - 1] <--- ???
    fadd d0, d0, d1
    fmov d1, #0.5
    fmul d0, d0, d1

.Lmedian_return:
    ret

.Lmedian_empty:
    fmov d0, xzr
    
    ret