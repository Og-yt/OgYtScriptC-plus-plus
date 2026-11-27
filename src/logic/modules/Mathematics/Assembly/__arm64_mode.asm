.text
.p2align 2
.global __arm64_mode
.def __arm64_mode; .scl 2; .type 32; .endef

__arm64_mode:
    // x0 = arr, w1 = size (> 0), x2 = sortedarr
    mov w3, #0

.Lmode_copy:
    ldr w4, [x0, w3, sxtw #2] // arr[i] <--- ???
    scvtf d1, w4              // (double)arr[i] <--- ???
    str d1, [x2, w3, sxtw #3] // sortedarr[i]
    add w3, w3, #1            // w3++, w3 = w3 + 1
    
    cmp w3, w1
    b.lt .Lmode_copy

    // bubble sort. w3 is the exclusive upper bound for j.
    sub w3, w1, #1 // w3 = w1 - 1

.Lmode_sort_outer:
    cbz w3, .Lmode_scan_init
    mov w4, #0 // w4 = 0

.Lmode_sort_inner:
    add w5, w4, #1            // w5++, w5 = w4 + 1
    ldr d1, [x2, w4, sxtw #3] // <--- ???
    ldr d2, [x2, w5, sxtw #3] // <--- ???

    fcmp d1, d2
    b.le .Lmode_sort_next
    /*
    if (d1 <= d2)
    {
        .Lmode_sort_next block --> |
    }
    */

    str d2, [x2, w4, sxtw #3]
    str d1, [x2, w5, sxtw #3]

.Lmode_sort_next:
    mov w4, w5
    
    cmp w4, w3
    b.lt .Lmode_sort_inner

    sub w3, w3, #1 // <--- decrement
    b .Lmode_sort_outer

.Lmode_scan_init:
    ldr d0, [x2]
    fmov d1, d0

    mov w3, #1
    mov w4, #1
    mov w5, #1

.Lmode_scan:
    cmp w3, w1
    b.ge .Lmode_finish
    
    ldr d2, [x2, w3, sxtw #3]
    fcmp d2, d1
    b.ne .Lmode_new_run

    add w5, w5, #1 // increment
    b .Lmode_scan_next

.Lmode_new_run:
    cmp w5, w4
    b.le .Lmode_reset_run

    mov w4, w5
    fmov d0, d1

.Lmode_reset_run:
    fmov d1, d2
    mov w5, #1

.Lmode_scan_next:
    add w3, w3, #1 // increment
    b .Lmode_scan

.Lmode_finish:
    // Check the last run, which has no following value.
    cmp w5, w4
    b.le .Lmode_return

    fmov d0, d1

.Lmode_return:
    ret