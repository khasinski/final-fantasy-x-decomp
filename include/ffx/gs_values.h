#ifndef FFX_GS_VALUES_H
#define FFX_GS_VALUES_H

/* Values of GIF tags and GS registers. The user brings the type u64. */
#define GIF_TAG_EOP 0x8000
#define SCE_GIF_SET_TAG(nloop, eop, pre, prim, flg, nreg) \
    ((u64)(nloop) | ((u64)(eop) << 15) | ((u64)(pre) << 46) | ((u64)(prim) << 47) | \
     ((u64)(flg) << 58) | ((u64)(nreg) << 60))

/* SCE_GS_SET_* register value builders (same layout as the Sony SDK macros) */
#define SCE_GS_SET_FRAME(fbp, fbw, psm, fbmsk) \
    ((u64)(fbp) | ((u64)(fbw) << 16) | ((u64)(psm) << 24) | ((u64)(fbmsk) << 32))

#define SCE_GS_SET_XYOFFSET(x, y) ((u64)(x) | ((u64)(y) << 32))

#define SCE_GS_SET_ALPHA(a, b, c, d, fix) \
    ((u64)(a) | ((u64)(b) << 2) | ((u64)(c) << 4) | ((u64)(d) << 6) | ((u64)(fix) << 32))

#define SCE_GS_SET_SCISSOR(x0, x1, y0, y1) \
    ((u64)(x0) | ((u64)(x1) << 16) | ((u64)(y0) << 32) | ((u64)(y1) << 48))

#define SCE_GS_SET_TEST(ate, atst, aref, afail, date, datm, zte, ztst) \
    ((u64)(ate) | ((u64)(atst) << 1) | ((u64)(aref) << 4) | ((u64)(afail) << 12) | \
     ((u64)(date) << 14) | ((u64)(datm) << 15) | ((u64)(zte) << 16) | ((u64)(ztst) << 17))

#define SCE_GS_SET_TEX0(tbp0, tbw, psm, tw, th, tcc, tfx, cbp, cpsm, csm, csa, cld) \
    ((u64)(tbp0) | ((u64)(tbw) << 14) | ((u64)(psm) << 20) | ((u64)(tw) << 26) | \
     ((u64)(th) << 30) | ((u64)(tcc) << 34) | ((u64)(tfx) << 35) | ((u64)(cbp) << 37) | \
     ((u64)(cpsm) << 51) | ((u64)(csm) << 55) | ((u64)(csa) << 56) | ((u64)(cld) << 61))

#define SCE_GS_SET_TEX1(lcm, mxl, mmag, mmin, mtba, l, k) \
    ((u64)(lcm) | ((u64)(mxl) << 2) | ((u64)(mmag) << 5) | ((u64)(mmin) << 6) | \
     ((u64)(mtba) << 9) | ((u64)(l) << 19) | ((u64)(k) << 32))

#define SCE_GS_SET_CLAMP(wms, wmt, minu, maxu, minv, maxv) \
    ((u64)(wms) | ((u64)(wmt) << 2) | ((u64)(minu) << 4) | ((u64)(maxu) << 14) | \
     ((u64)(minv) << 24) | ((u64)(maxv) << 34))

#define SCE_GS_SET_FOGCOL(r, g, b) ((u64)(r) | ((u64)(g) << 8) | ((u64)(b) << 16))

#define SCE_GS_SET_ZBUF(zbp, psm, zmsk) \
    ((u64)(zbp) | ((u64)(psm) << 24) | ((u64)(zmsk) << 32))

#define SCE_GS_SET_TEXA(ta0, aem, ta1) ((u64)(ta0) | ((u64)(aem) << 15) | ((u64)(ta1) << 32))

/* The primitive, for the field prim of a GIF tag: shape, Gouraud, textured, fogged, blended, antialiased, coordinates as UV. */
#define SCE_GS_SET_PRIM(prim, iip, tme, fge, abe, aa1, fst, ctxt, fix) \
    ((u64)(prim) | ((u64)(iip) << 3) | ((u64)(tme) << 4) | ((u64)(fge) << 5) | ((u64)(abe) << 6) | \
     ((u64)(aa1) << 7) | ((u64)(fst) << 8) | ((u64)(ctxt) << 9) | ((u64)(fix) << 10))

#define SCE_GS_PSMCT16S 0x0A
#define SCE_GS_PSMZ24 0x31

/* The registers that a GIF tag lists, the first in the lowest four bits. AD: value and register address. NOP: skipped,
 * fills the list up to whole quadwords. */
#define GIF_REG_PRIM   0ULL
#define GIF_REG_RGBAQ  1ULL
#define GIF_REG_ST     2ULL
#define GIF_REG_UV     3ULL
#define GIF_REG_XYZF2  4ULL
#define GIF_REG_XYZ2   5ULL
#define GIF_REG_TEX0_1 6ULL
#define GIF_REG_CLAMP_1 8ULL
#define GIF_REG_AD     14ULL
#define GIF_REG_NOP    15ULL
#define GIF_REGS_AD(n) (0xEEEEEEEEEEEEEEEEULL >> (64 - 4 * (n)))
#define GIF_REGS2(a, b) ((a) | ((b) << 4))
#define GIF_REGS3(a, b, c) (GIF_REGS2(a, b) | ((c) << 8))
#define GIF_REGS4(a, b, c, d) (GIF_REGS2(a, b) | (GIF_REGS2(c, d) << 8))
/* The same three registers for each corner of a triangle. */
#define GIF_REGS_TRIANGLE(a, b, c) (GIF_REGS3(a, b, c) | (GIF_REGS3(a, b, c) << 12) | (GIF_REGS3(a, b, c) << 24))

/* The values in g_GsEnvInitPacket, the registers of a normal picture, read as an array of u64 (GsEnvPacket of gs_env.h). */
#define GS_ENV_FRAME 4
#define GS_ENV_ZBUF  6
#define GS_ENV_TEST  12

/* The two halves of the scratchpad: one packet is written while the other is sent. AT: behind `skip` quadwords, which
 * hold a packet of their own. The user brings the type Qword. */
#define SCRATCHPAD_BANK_AT(bank, skip) ((bank) == 0 ? (Qword *)0x70000000 + (skip) : (Qword *)0x70002000 + (skip))
#define SCRATCHPAD_BANK(bank) SCRATCHPAD_BANK_AT(bank, 0)

#endif
