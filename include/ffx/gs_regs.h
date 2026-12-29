#ifndef FFX_GS_REGS_H
#define FFX_GS_REGS_H

/* Privileged GS registers. Some transfer paths access only the low byte. */
#define GS_CSR_ADDR     0x12001000
#define GS_IMR_ADDR     0x12001010
#define GS_BUSDIR_ADDR  0x12001040
#define GS_CSR_FINISH   0x02

/* GS register addresses (A+D) */
#define GS_REG_PRIM       0x00
#define GS_REG_RGBAQ      0x01
#define GS_REG_XYZ2       0x05
#define GS_REG_TEX0_1     0x06
#define GS_REG_CLAMP_1    0x08
#define GS_REG_FOG        0x0A
#define GS_REG_XYZ3       0x0D
#define GS_REG_TEX1_1     0x14
#define GS_REG_TEX2_1     0x16
#define GS_REG_XYOFFSET_1 0x18
#define GS_REG_XYOFFSET_2 0x19
#define GS_REG_TEXA       0x3B
#define GS_REG_FOGCOL     0x3D
#define GS_REG_TEXFLUSH   0x3F
#define GS_REG_SCISSOR_1  0x40
#define GS_REG_ALPHA_1    0x42
#define GS_REG_ALPHA_2    0x43
#define GS_REG_DTHE       0x45
#define GS_REG_COLCLAMP   0x46
#define GS_REG_TEST_1     0x47
#define GS_REG_TEST_2     0x48
#define GS_REG_PABE       0x49
#define GS_REG_FBA_1      0x4A
#define GS_REG_FRAME_1    0x4C
#define GS_REG_FRAME_2    0x4D
#define GS_REG_ZBUF_1     0x4E
#define GS_REG_ZBUF_2     0x4F
#define GS_REG_BITBLTBUF  0x50
#define GS_REG_TRXPOS     0x51
#define GS_REG_TRXREG     0x52
#define GS_REG_TRXDIR     0x53
#define GS_REG_HWREG      0x54

#endif /* FFX_GS_REGS_H */
