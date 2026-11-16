.text
.align 2
.global BuildIPv4Header

// not return
BuildIPv4Header:
    // version = 4, IHL = 5
    mov w1, #0x45
    strb w1, [x0]

    // DSCP / ECM
    strb wzr, [x0, #1]

    // Total Length = 20
    mov w1, #0
    strb w1, [x0, #2]
    mov w1, #20
    strb w1, [x0, #3]

    // Identification = 0
    strh wzr, [x0, #4]

    // Flags / Fragment Offset = 0
    strh wzr, [x0, #6]

    // TTL = 64
    mov w1, 64
    strb w1, [x0, #8]

    // Protocol = TCP (6)
    mov w1, #6
    strb w1, [x0, #9]

    // Header Checksum = 0
    strh wzr, [x0, #10]

    // Source IP = 192.168.1.10
    mov w1, #192
    strb w1, [x0, #12]

    mov w1, #168
    strb w1, [x0, #13]

    mov w1, #1
    strb w1, [x0, #14]

    mov w1, #10
    strb w1, [x0, #15]

    // Destination IP = 192.168.1.20
    mov w1, #192
    strb w1, [x0, #16]

    mov w1, #168
    strb w1, [x0, #17]

    mov w1, #1
    strb w1, [x0, #18]

    mov w1, #20
    strb w1, [x0, #19]

    ret