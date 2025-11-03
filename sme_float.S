.text
.global sme_add_float_arrays
.type sme_add_float_arrays, %function
sme_add_float_arrays:
    smstart sm
    mov     x4, #0
    ptrue p0.s

1:
    whilelt p1.s, x4, x3
    ld1w    {z0.s}, p1/z, [x0, x4, lsl #2]
    ld1w    {z1.s}, p1/z, [x1, x4, lsl #2]

    fadd z2.s, z0.s, z1.s
    st1w {z2.s}, p1, [x2, x4, lsl #2]

    incw x4
    whilelt p1.s, x4, x3
    b.any 1b

    smstop sm

    ret
