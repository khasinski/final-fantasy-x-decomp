.include "/work/wip/game/op/check_002CBCC0/seeded_entry.s"

# Position-independent VU0 matrix product from the resident PAL executable.
.text
.balign 16
.globl retail_matrix_product
retail_matrix_product:
    .incbin "/work/baserom/SCES_504.90", 0x1dde38, 0x44
