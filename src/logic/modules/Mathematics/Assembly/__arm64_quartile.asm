.text
.p2align 2
.global __arm64_quartile
.def __arm64_quartile; .scl 2; .type 32; .endef

__arm64_quartile:
    mov w4, #0

.Lquartile_copy:
    ldr w5, [x0, w4, sxtw #2]
    str w5, [x2, w4, sxtw #2]
    add w4, w4, #1

    cmp w4, w1
    b.lt .Lquartile_copy

    // bubble sort
    sub w4, w1, #1 // w4++

.Lquartile_sort_outer:
    cbz w4, .Lquartile_medians
    mov w5, #0

.Lquartile_sort_inner:
    add w6, w5, #1
    ldr w7, [x2, w5, sxtw #2]
    ldr w8, [x2, w6, sxtw #2]

    cmp w7, w8
    b.le .Lquartile_sort_next

    str w8, [x2, w5, sxtw #2]
    str w7, [x2, w6, sxtw #2]

.Lquartile_sort_next:
    mov w5, w6

    cmp w5, w4
    b.lt .Lquartile_sort_inner
    sub w4, w4, #1 // w4--
    b .Lquartile_sort_outer

.Lquartile_medians:
    lsr w4, w1, #1
    mov w5, #0
    mov w6, w4
    mov w7, #0

.Lquartile_segment_median:
    cbz w6, .Lquartile_empty_segment

    lsr w8, w6, #1
    add w8, w5, w8
    ldr w9, [x2, w8, sxtw #2]

    scvtf d0, w9

    tbnz w6, #0, .Lquartile_store

    sub w8, w8, #1 // w8--
    ldr w9, [x2, w8, sxtw #2]
    scvtf s1, w9
    fadd d0, d0, d1
    fmov d1, #0.5
    fmul d0, d0, d1 // *=
    b .Lquartile_store

.Lquartile_empty_segment:
    fmov d0, xzr

.Lquartile_store:
    str d0, [x3, w7, sxtw #3]
    add w7, w7, #1 // w7++

    cmp w7, #1
    b.eq .Lquartile_prepare_q2
    cmp w7, #2
    b.eq .Lquartile_prepare_q3
    
    ret

.Lquartile_prepare_q2: 
    mov w6, w1
    b .Lquartile_segment_median

.Lquartile_prepare_q3:
    sub w5, w1, w4
    mov w6, w4

    b .Lquartile_segment_median